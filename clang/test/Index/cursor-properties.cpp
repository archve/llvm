struct Foo {
  void normal();
  void bar() const;
  void bar() volatile;
  void bar() const volatile;
  constexpr int baz() { return 1; }
};
constexpr int x = 42;
int y = 1;

// RUN: c-index-test -test-print-type --std=c++14 %s | FileCheck %s
// CHECK: CXXMethod=normal:2:8 [type=void ()] [typekind=FunctionProto] [resulttype=void] [resulttypekind=Void] [isPOD=0]
// CHECK: CXXMethod=bar:3:8 (const) [type=void () const] [typekind=FunctionProto] [resulttype=void] [resulttypekind=Void] [isPOD=0]
// CHECK: CXXMethod=bar:4:8 (volatile) [type=void () volatile] [typekind=FunctionProto] [resulttype=void] [resulttypekind=Void] [isPOD=0]
// CHECK: CXXMethod=bar:5:8 (const) (volatile) [type=void () const volatile] [typekind=FunctionProto] [resulttype=void] [resulttypekind=Void] [isPOD=0]
// CHECK: CXXMethod=baz:6:17 (Definition) (constexpr) [type=int ()] [typekind=FunctionProto] [resulttype=int] [resulttypekind=Int] [isPOD=0]
// CHECK: VarDecl=x:8:15 (Definition) (constexpr) [type=const int] [typekind=Int] const [isPOD=1]
// CHECK: VarDecl=y:9:5 (Definition) [type=int] [typekind=Int] [isPOD=1]
