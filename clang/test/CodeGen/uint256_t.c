// RUN: %clang_cc1 %s -emit-llvm -o - -triple=x86_64-apple-darwin9 | FileCheck %s

// Basic arithmetic code generation for __uint256_t / __int256_t.
// Verifies that all operations lower to i256 LLVM IR.

// CHECK-LABEL: define{{.*}} i256 @add256(i256
// CHECK: add nsw i256
__int256_t add256(__int256_t a, __int256_t b) { return a + b; }

// CHECK-LABEL: define{{.*}} i256 @sub256(i256
// CHECK: sub nsw i256
__int256_t sub256(__int256_t a, __int256_t b) { return a - b; }

// CHECK-LABEL: define{{.*}} i256 @mul256(i256
// CHECK: mul i256
__uint256_t mul256(__uint256_t a, __uint256_t b) { return a * b; }

// CHECK-LABEL: define{{.*}} i256 @div256(i256
// CHECK: udiv i256
__uint256_t div256(__uint256_t a, __uint256_t b) { return a / b; }

// CHECK-LABEL: define{{.*}} i256 @sdiv256(i256
// CHECK: sdiv i256
__int256_t sdiv256(__int256_t a, __int256_t b) { return a / b; }

// Bitwise operations -- core of Hamming distance / popcount patterns
// CHECK-LABEL: define{{.*}} i256 @xor256(i256
// CHECK: xor i256
__uint256_t xor256(__uint256_t a, __uint256_t b) { return a ^ b; }

// CHECK-LABEL: define{{.*}} i256 @and256(i256
// CHECK: and i256
__uint256_t and256(__uint256_t a, __uint256_t b) { return a & b; }

// CHECK-LABEL: define{{.*}} i256 @or256(i256
// CHECK: or i256
__uint256_t or256(__uint256_t a, __uint256_t b) { return a | b; }

// CHECK-LABEL: define{{.*}} i256 @not256(i256
// CHECK: xor i256 %{{.*}}, -1
__uint256_t not256(__uint256_t a) { return ~a; }

// CHECK-LABEL: define{{.*}} i256 @shl256(i256
// CHECK: shl i256
__uint256_t shl256(__uint256_t a, __uint256_t b) { return a << b; }

// CHECK-LABEL: define{{.*}} i256 @lshr256(i256
// CHECK: lshr i256
__uint256_t lshr256(__uint256_t a, __uint256_t b) { return a >> b; }

// CHECK-LABEL: define{{.*}} i256 @ashr256(i256
// CHECK: ashr i256
__int256_t ashr256(__int256_t a, __int256_t b) { return a >> b; }

// Widening conversion from uint64_t
// CHECK-LABEL: define{{.*}} i256 @widen(i64
// CHECK: zext i64 %{{.*}} to i256
__uint256_t widen(unsigned long long x) { return (__uint256_t)x; }

// Narrowing conversion to uint64_t
// CHECK-LABEL: define{{.*}} i64 @narrow(i256
// CHECK: trunc i256 %{{.*}} to i64
unsigned long long narrow(__uint256_t x) { return (unsigned long long)x; }

// Conversion between i128 and i256
// CHECK-LABEL: define{{.*}} i256 @from128(i128
// CHECK: sext i128 %{{.*}} to i256
__int256_t from128(__int128_t x) { return (__int256_t)x; }

// CHECK-LABEL: define{{.*}} i128 @to128(i256
// CHECK: trunc i256 %{{.*}} to i128
__int128_t to128(__int256_t x) { return (__int128_t)x; }

// Comparison
// CHECK-LABEL: define{{.*}} i32 @cmp_eq(i256
// CHECK: icmp eq i256
int cmp_eq(__int256_t a, __int256_t b) { return a == b; }

// CHECK-LABEL: define{{.*}} i32 @cmp_slt(i256
// CHECK: icmp slt i256
int cmp_slt(__int256_t a, __int256_t b) { return a < b; }

// CHECK-LABEL: define{{.*}} i32 @cmp_ult(i256
// CHECK: icmp ult i256
int cmp_ult(__uint256_t a, __uint256_t b) { return a < b; }

// Unsigned remainder
// CHECK-LABEL: define{{.*}} i256 @urem256(i256
// CHECK: urem i256
__uint256_t urem256(__uint256_t a, __uint256_t b) { return a % b; }

// Signed remainder
// CHECK-LABEL: define{{.*}} i256 @srem256(i256
// CHECK: srem i256
__int256_t srem256(__int256_t a, __int256_t b) { return a % b; }

// Unary minus
// CHECK-LABEL: define{{.*}} i256 @neg256(i256
// CHECK: sub nsw i256 0,
__int256_t neg256(__int256_t a) { return -a; }

// Bool conversion
// CHECK-LABEL: define{{.*}} i32 @bool256(i256
// CHECK: icmp ne i256 %{{.*}}, 0
int bool256(__uint256_t a) { return !!a; }

// ===----------------------------------------------------------------------===
// Comprehensive cast / conversion tests
// ===----------------------------------------------------------------------===

// --- Widening: signed small -> signed i256 (sign-extend) ---

// CHECK-LABEL: define{{.*}} i256 @widen_schar(
// CHECK: sext i8 %{{.*}} to i256
__int256_t widen_schar(signed char x) { return (__int256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_short(
// CHECK: sext i16 %{{.*}} to i256
__int256_t widen_short(short x) { return (__int256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_int(
// CHECK: sext i32 %{{.*}} to i256
__int256_t widen_int(int x) { return (__int256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_long(
// CHECK: sext i64 %{{.*}} to i256
__int256_t widen_long(long long x) { return (__int256_t)x; }

// --- Widening: unsigned small -> unsigned i256 (zero-extend) ---

// CHECK-LABEL: define{{.*}} i256 @widen_uchar(
// CHECK: zext i8 %{{.*}} to i256
__uint256_t widen_uchar(unsigned char x) { return (__uint256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_ushort(
// CHECK: zext i16 %{{.*}} to i256
__uint256_t widen_ushort(unsigned short x) { return (__uint256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_uint(
// CHECK: zext i32 %{{.*}} to i256
__uint256_t widen_uint(unsigned int x) { return (__uint256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_ulong(
// CHECK: zext i64 %{{.*}} to i256
__uint256_t widen_ulong(unsigned long long x) { return (__uint256_t)x; }

// --- Widening: unsigned i128 -> unsigned i256 (zero-extend) ---

// CHECK-LABEL: define{{.*}} i256 @widen_u128(
// CHECK: zext i128 %{{.*}} to i256
__uint256_t widen_u128(__uint128_t x) { return (__uint256_t)x; }

// --- Widening: signed small -> unsigned i256 (sign-extend then implicit) ---
// C semantics: cast to __int256_t first (sext), then to __uint256_t (nop).
// The compiler folds this to sext directly to i256.

// CHECK-LABEL: define{{.*}} i256 @widen_schar_to_u256(
// CHECK: sext i8 %{{.*}} to i256
__uint256_t widen_schar_to_u256(signed char x) { return (__uint256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @widen_int_to_u256(
// CHECK: sext i32 %{{.*}} to i256
__uint256_t widen_int_to_u256(int x) { return (__uint256_t)x; }

// --- Narrowing: i256 -> small types (truncate) ---

// CHECK-LABEL: define{{.*}} signext i8 @narrow_to_schar(i256
// CHECK: trunc i256 %{{.*}} to i8
signed char narrow_to_schar(__int256_t x) { return (signed char)x; }

// CHECK-LABEL: define{{.*}} zeroext i8 @narrow_to_uchar(i256
// CHECK: trunc i256 %{{.*}} to i8
unsigned char narrow_to_uchar(__uint256_t x) { return (unsigned char)x; }

// CHECK-LABEL: define{{.*}} signext i16 @narrow_to_short(i256
// CHECK: trunc i256 %{{.*}} to i16
short narrow_to_short(__int256_t x) { return (short)x; }

// CHECK-LABEL: define{{.*}} zeroext i16 @narrow_to_ushort(i256
// CHECK: trunc i256 %{{.*}} to i16
unsigned short narrow_to_ushort(__uint256_t x) { return (unsigned short)x; }

// CHECK-LABEL: define{{.*}} i32 @narrow_to_int(i256
// CHECK: trunc i256 %{{.*}} to i32
int narrow_to_int(__int256_t x) { return (int)x; }

// CHECK-LABEL: define{{.*}} i32 @narrow_to_uint(i256
// CHECK: trunc i256 %{{.*}} to i32
unsigned int narrow_to_uint(__uint256_t x) { return (unsigned int)x; }

// CHECK-LABEL: define{{.*}} i64 @narrow_to_long(i256
// CHECK: trunc i256 %{{.*}} to i64
long long narrow_to_long(__int256_t x) { return (long long)x; }

// CHECK-LABEL: define{{.*}} i64 @narrow_to_ulong(i256
// CHECK: trunc i256 %{{.*}} to i64
unsigned long long narrow_to_ulong(__uint256_t x) {
  return (unsigned long long)x;
}

// --- Narrowing: i256 -> i128 (unsigned) ---

// CHECK-LABEL: define{{.*}} i128 @narrow_to_u128(i256
// CHECK: trunc i256 %{{.*}} to i128
__uint128_t narrow_to_u128(__uint256_t x) { return (__uint128_t)x; }

// --- Cross-sign: signed <-> unsigned i256 (no-op, same bit pattern) ---

// CHECK-LABEL: define{{.*}} i256 @signed_to_unsigned(i256
// CHECK-NOT: ext
// CHECK-NOT: trunc
// CHECK: ret i256
__uint256_t signed_to_unsigned(__int256_t x) { return (__uint256_t)x; }

// CHECK-LABEL: define{{.*}} i256 @unsigned_to_signed(i256
// CHECK-NOT: ext
// CHECK-NOT: trunc
// CHECK: ret i256
__int256_t unsigned_to_signed(__uint256_t x) { return (__int256_t)x; }

// --- Multi-step: negative char -> signed i256 (sign-extension across
// 248 bits) ---
// This verifies that (int256_t)(char)-42 produces a 256-bit -42
// via sign-extension, not a large positive number.

// CHECK-LABEL: define{{.*}} i256 @neg_char_to_i256(
// CHECK: sext i8 %{{.*}} to i256
__int256_t neg_char_to_i256(signed char x) { return x; }

// --- Implicit conversions (no explicit cast) ---

// CHECK-LABEL: define{{.*}} i256 @implicit_int_to_i256(
// CHECK: sext i32 %{{.*}} to i256
__int256_t implicit_int_to_i256(int x) { return x; }

// CHECK-LABEL: define{{.*}} i32 @implicit_i256_to_int(i256
// CHECK: trunc i256 %{{.*}} to i32
int implicit_i256_to_int(__int256_t x) { return x; }
