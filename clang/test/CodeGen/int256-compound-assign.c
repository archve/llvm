// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-llvm -o - %s | FileCheck %s

// Verify IR generation for __int256_t compound assignment and increment ops.

// CHECK-LABEL: define{{.*}} void @test_add_assign
// CHECK: add nsw i256
void test_add_assign(__int256_t *p, __int256_t v) { *p += v; }

// CHECK-LABEL: define{{.*}} void @test_sub_assign
// CHECK: sub nsw i256
void test_sub_assign(__int256_t *p, __int256_t v) { *p -= v; }

// CHECK-LABEL: define{{.*}} void @test_mul_assign
// CHECK: mul nsw i256
void test_mul_assign(__int256_t *p, __int256_t v) { *p *= v; }

// CHECK-LABEL: define{{.*}} void @test_shl_assign
// CHECK: shl i256
void test_shl_assign(__int256_t *p, int n) { *p <<= n; }

// CHECK-LABEL: define{{.*}} void @test_shr_assign
// CHECK: ashr i256
void test_shr_assign(__int256_t *p, int n) { *p >>= n; }

// CHECK-LABEL: define{{.*}} void @test_ushr_assign
// CHECK: lshr i256
void test_ushr_assign(__uint256_t *p, int n) { *p >>= n; }

// CHECK-LABEL: define{{.*}} void @test_and_assign
// CHECK: and i256
void test_and_assign(__int256_t *p, __int256_t v) { *p &= v; }

// CHECK-LABEL: define{{.*}} void @test_or_assign
// CHECK: or i256
void test_or_assign(__int256_t *p, __int256_t v) { *p |= v; }

// CHECK-LABEL: define{{.*}} void @test_xor_assign
// CHECK: xor i256
void test_xor_assign(__int256_t *p, __int256_t v) { *p ^= v; }

// CHECK-LABEL: define{{.*}} i256 @test_pre_inc
// CHECK: add nsw i256 %{{.*}}, 1
__int256_t test_pre_inc(__int256_t a) { return ++a; }

// CHECK-LABEL: define{{.*}} i256 @test_pre_dec
// CHECK: add nsw i256 %{{.*}}, -1
__int256_t test_pre_dec(__int256_t a) { return --a; }

// CHECK-LABEL: define{{.*}} i256 @test_post_inc
// CHECK: add nsw i256 %{{.*}}, 1
__int256_t test_post_inc(__int256_t *p) { return (*p)++; }

// CHECK-LABEL: define{{.*}} i256 @test_post_dec
// CHECK: add nsw i256 %{{.*}}, -1
__int256_t test_post_dec(__int256_t *p) { return (*p)--; }
