// RUN: %clang_cc1 -triple x86_64-linux-gnu -O1 -emit-llvm -o - %s | FileCheck %s --check-prefix=IR
// RUN: %clang_cc1 -triple x86_64-linux-gnu -O1 -S -o - %s | FileCheck %s --check-prefix=ASM

// Verify that _BitInt widths between 129 and 256 route through i256 (__oi)
// division builtins. This is a side effect of MaxDivRemBitWidthSupported=256
// on 64-bit targets: the LLVM backend promotes division operands to i256 and
// calls the 256-bit builtins.

// --- _BitInt(192): signed div/mod ---

// IR-LABEL: define{{.*}} void @sdiv192
// IR: sdiv i192
// ASM-LABEL: sdiv192:
// ASM: callq __divoi3@PLT
_BitInt(192) sdiv192(_BitInt(192) a, _BitInt(192) b) { return a / b; }

// IR-LABEL: define{{.*}} void @smod192
// IR: srem i192
// ASM-LABEL: smod192:
// ASM: callq __modoi3@PLT
_BitInt(192) smod192(_BitInt(192) a, _BitInt(192) b) { return a % b; }

// --- _BitInt(192): unsigned div/mod ---

// IR-LABEL: define{{.*}} void @udiv192
// IR: udiv i192
// ASM-LABEL: udiv192:
// ASM: callq __udivoi3@PLT
unsigned _BitInt(192) udiv192(unsigned _BitInt(192) a, unsigned _BitInt(192) b) { return a / b; }

// IR-LABEL: define{{.*}} void @umod192
// IR: urem i192
// ASM-LABEL: umod192:
// ASM: callq __umodoi3@PLT
unsigned _BitInt(192) umod192(unsigned _BitInt(192) a, unsigned _BitInt(192) b) { return a % b; }

// --- _BitInt(200): non-power-of-2 width ---

// IR-LABEL: define{{.*}} void @sdiv200
// IR: sdiv i200
// ASM-LABEL: sdiv200:
// ASM: callq __divoi3@PLT
_BitInt(200) sdiv200(_BitInt(200) a, _BitInt(200) b) { return a / b; }

// IR-LABEL: define{{.*}} void @udiv200
// IR: udiv i200
// ASM-LABEL: udiv200:
// ASM: callq __udivoi3@PLT
unsigned _BitInt(200) udiv200(unsigned _BitInt(200) a, unsigned _BitInt(200) b) { return a / b; }
