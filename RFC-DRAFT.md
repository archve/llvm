# [RFC] Add `__int256`/`__uint256` builtin types to Clang

Hi,

I'm Xavier Roche, a search engineer at Algolia. I'm not a compiler specialist
-- I'm a user of LLVM/Clang who needs 256-bit integers in production and built a
proof-of-concept to explore whether a builtin type is feasible. This RFC is a
request for guidance as much as a proposal.

**Full disclosure**: This PoC was developed with substantial AI assistance
(Claude Code). I made all design decisions and reviewed every line, but I don't
have the deep LLVM expertise that many of you have. Some design choices --
particularly around ABI -- are almost certainly wrong or at least debatable. I'm
posting this to get expert feedback, not to claim this is ready.

## What and why

I'd like to add `__int256` / `__uint256` as builtin types in Clang, mirroring
`__int128`. The motivation is the performance gap between `__int128` (register
ABI) and `_BitInt(256)` (sret/byval ABI). On x86-64:

| Operation | `__uint256_t` | `_BitInt(256)` | Speedup |
|-----------|:---:|:---:|:---:|
| add | 1.53 ns | 5.36 ns | 3.5x |
| udiv | 13.16 ns | 19.83 ns | 1.5x |
| popcount | 0.85 ns | 5.19 ns | 6.1x |
| cmp (lt) | 0.93 ns | 4.98 ns | 5.4x |

Both types produce identical `i256` LLVM IR. The difference is entirely ABI
overhead: `__int256` passes arguments in registers, `_BitInt(256)` uses stack
memory. The speedups disappear within a single TU when the compiler can inline.

Use cases: neural search (Hamming distance on 256-bit LSH hashes), database
analytics (ClickHouse moved to `_BitInt(256)` for
[4.7x mul / 20x div speedup](https://github.com/ClickHouse/ClickHouse/pull/73658)),
cryptography (secp256k1, Curve25519), blockchain (EVM 256-bit words).

## Prior art

- **`__int128` in Clang/GCC**: The direct precedent. Shipping for over a decade
  with register-based ABI on 64-bit targets.
- **GCC OImode**: GCC's machine description defines `OImode` (OctaInteger,
  256-bit) but does not expose it as a usable type.
  `__attribute__((__mode__(__OI__)))` produces `error: unable to emulate 'OI'`.
  A [2012 patch series](https://gcc.gnu.org/legacy-ml/gcc-patches/2012-07/msg00530.html)
  proposed `__int256` for GCC but was never completed.
- No compiler currently provides `__int256` as a builtin type.

## Proof of concept

A complete vertical slice is available as draft
[PR #182733](https://github.com/llvm/llvm-project/pull/182733) (16 commits,
~297 files). It covers Clang (type system, AST, sema, codegen, mangling),
LLVM backends (X86, AArch64, data layout), compiler-rt (39 builtins + UBSan),
libc++, LLDB, libc, and Flang. Test results: `check-clang` (50,710 tests, 0 failures), `check-llvm`
(72,106 tests, 0 failures), `check-builtins` (267 tests, 200 pass, 0
failures), and compiler-rt builtins pass on x86-64, AArch64, and RISC-V 64 via
QEMU (39 tests x 3 architectures = 117/117).

Baseline codegen test pre-patches (independent of this work):
[#183586](https://github.com/llvm/llvm-project/pull/183586) (X86),
[#183587](https://github.com/llvm/llvm-project/pull/183587) (AArch64),
[#183588](https://github.com/llvm/llvm-project/pull/183588) (RISCV).

Most of the implementation is mechanical, following the `__int128` pattern in
each file. The compiler-rt builtins are the largest new-code component.

## Areas where I need expert input

I've tried to follow `__int128`'s design throughout, but `__int128` fits neatly
within existing ABI specifications (2 eightbytes on x86-64 SysV, 16 bytes on
AArch64 AAPCS). `__int256` does not. **The ABI story is the weakest part of
this proposal**, and I'm aware several choices may be wrong.

### 1. x86-64 SysV: register bypass for a MEMORY-class type

`__int256` is 4 eightbytes, which exceeds the SysV 2-eightbyte limit.
`classify()` correctly returns MEMORY. However, the existing non-aggregate
bypass in `getIndirectResult()` converts scalar builtins (excluding `_BitInt`)
to `ABIArgInfo::getDirect()`, producing `i256` in IR. The backend splits this
into 4 x i64 and assigns registers.

This is technically a SysV ABI deviation. The bypass exists upstream for all
scalar builtins, but `__int128` never needed it (it fits within the spec).
**Should `__int256` use strict MEMORY-class passing instead?** That would match
`_BitInt(256)` behavior but sacrifice the performance advantage.

### 2. AArch64 AAPCS: >16-byte type in registers

On AArch64, `__int256` passes arguments and return values in x0-x3 (4 GPRs).
An identity function compiles to a single `ret`. But the AAPCS may require
indirect passing for types >16 bytes (a 32-byte struct goes indirect).
**Is direct register passing acceptable for a builtin scalar, or does AAPCS
conformance require indirect?** I don't have the expertise to answer this.

### 3. Other 64-bit targets: untested ABI behavior

`hasInt256Type()` defaults to `pointerWidth >= 64`, meaning `__int256` is
enabled on all 64-bit targets: PPC64, s390x, MIPS N64, SPARC64, LoongArch64,
BPF, VE, WebAssembly64, etc. I've only tested x86-64, AArch64, and RISC-V 64.
On PPC64 SVR4, `__int256_t` falls through to `getDirect()` with no size check
for non-aggregate scalars -- this probably passes 256 bits in registers, which
may violate the ELFv2 ABI. **Should `__int256` initially be restricted to
x86-64 and AArch64, with other targets added after ABI review?**

### 4. One-size-fits-all 32-byte alignment

All targets use 32-byte natural alignment. This may be wrong -- alignment should
probably be platform-specific (as lenary pointed out). `__int128` alignment
varies by target (16 bytes on most, but target-specific overrides exist).

### 5. Data layout blast radius

Adding `i256:256` to all 64-bit target data layout strings causes ~9,700 CI test
failures (CHECK pattern mismatches in `.ll` files, not actual bugs). Locally all
tests pass after regeneration via `update_llc_test_checks.py`. But the
regeneration scope is massive -- this is the largest practical obstacle to
upstreaming.

### 6. MaxDivRemBitWidthSupported raised to 256

This is raised on X86 and AArch64 (but not RISC-V, which stays at 128). It
routes i256 division through compiler-rt libcalls instead of the ExpandIRInsts
IR-level long-division (~600+ instructions inline). To be clear: this is a
**performance optimization, not a correctness fix** -- the ExpandIRInsts pass
(added in 2022) already handles wide division without crashing. This also
affects `_BitInt(N)` for 128 < N <= 256 as a side effect -- potentially
beneficial, but it changes existing behavior. **Should this be a separate PR?**

### 7. Naming and encoding choices

- Itanium mangling: `u7__int256` / `u8__uint256` (vendor-extended) -- no
  coordination with Itanium ABI maintainers
- Microsoft mangling: `$$_L` / `$$_M` -- arbitrary, could conflict
- Objective-C `@encode`: `w/W` -- arbitrary next pair after `t/T` (i128)
- compiler-rt prefix: `oi` (octa-integer) following si/di/ti convention
- `__SIZEOF_INT256__` macro: follows `__SIZEOF_INT128__` pattern

These are all educated guesses. Happy to change any of them.

### 8. libc++ `is_integral` = true

`__int256` satisfies `std::is_integral` (like `__int128`), while `_BitInt(256)`
does not (per C++ standard). This is intentional but could surprise users who
assume `is_integral` only applies to standard types.

### 9. CUDA accepts `__int256` on all device targets

CUDA inherits the host type system, so `__int256` is accepted in CUDA mode even
though GPU hardware has no 256-bit integer support. SYCL correctly rejects it
on SPIR targets. **Should CUDA be more restrictive?**

## What this RFC is NOT

- Not a proposal to standardize 256-bit integers in C/C++
- Not a final patch series -- pending community feedback
- Not claiming `_BitInt(256)` should be replaced or deprecated

## Open questions

1. **Is a builtin `__int256` worth the maintenance cost?** The implementation
   mirrors `__int128` mechanically, but it's still ~297 files to maintain. I am
   willing to maintain these patches long-term.
2. **Should ABI be register-based or indirect?** The performance comes from
   register passing, but the ABI conformance is questionable on multiple targets.
3. **Target scope**: All 64-bit targets, or x86-64 + AArch64 initially?
4. **Is the `_BitInt` ABI the right thing to fix instead?** Improving
   `_BitInt(256)` ABI for common widths would be a different effort with
   different tradeoffs (wouldn't address `is_integral`, `numeric_limits`, etc.).
5. **Should data layout changes be decoupled?** `i256:256` could be added to
   targets independently, reducing the blast radius.

## AI disclosure

This implementation was developed with AI assistance (Claude Code) under human
direction. ~43 hours of active pairing across 24 sessions, ~360 human prompts.
Only ~30% was writing code -- the rest was testing, review, git hygiene, and
communication. All commits carry `Assisted-by: Claude (Anthropic)` trailers per
the [LLVM AI Tool Policy](https://llvm.org/docs/DeveloperPolicy.html).

I (Xavier Roche) made all design decisions, reviewed every line, and ran all
testing. A
[retrospective](https://github.com/xroche/llvm-project/blob/add-int256-builtin-type/docs/ai-pairing-retrospective.md)
documents the full methodology including all 40 failure episodes.

## Links

- PoC: [PR #182733](https://github.com/llvm/llvm-project/pull/182733) (draft)
- Pre-patches: [#183586](https://github.com/llvm/llvm-project/pull/183586),
  [#183587](https://github.com/llvm/llvm-project/pull/183587),
  [#183588](https://github.com/llvm/llvm-project/pull/183588)
- CTPOP vectorization (upstream): [#182830](https://github.com/llvm/llvm-project/pull/182830) by @RKSimon
