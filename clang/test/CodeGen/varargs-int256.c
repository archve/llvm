// RUN: %clang_cc1 -triple x86_64-linux-gnu -emit-llvm -o - %s | FileCheck %s
// RUN: %clang_cc1 -triple aarch64-linux-gnu -emit-llvm -o - %s | FileCheck %s

// Test that __int256 works correctly with variadic functions (va_arg).

typedef __builtin_va_list va_list;

// CHECK-LABEL: define{{.*}} i256 @va_int256
// CHECK: load i256, ptr %{{.*}}, align 32
__int256 va_int256(int n, ...) {
  va_list ap;
  __builtin_va_start(ap, n);
  __int256 v = __builtin_va_arg(ap, __int256);
  __builtin_va_end(ap);
  return v;
}

// Test passing __int256 to a variadic function call.
void callee(int, ...);

// CHECK-LABEL: define{{.*}} void @pass_int256
// CHECK: call void (i32, ...) @callee(i32 noundef 1, i256 noundef %
void pass_int256(__int256 x) {
  callee(1, x);
}
