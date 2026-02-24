! Test that -fruntime-trampoline is properly forwarded from driver to
! frontend, and that -fno-runtime-trampoline (default) works.

! RUN: %flang -### -fruntime-trampoline %s -o %t 2>&1 | FileCheck %s --check-prefix=ON
! RUN: %flang -### -fno-runtime-trampoline %s -o %t 2>&1 | FileCheck %s --check-prefix=OFF
! RUN: %flang -### %s -o %t 2>&1 | FileCheck %s --check-prefix=OFF
! RUN: %flang -### -fruntime-trampoline -fno-runtime-trampoline %s -o %t 2>&1 | FileCheck %s --check-prefix=OFF

! ON: "-fruntime-trampoline"
! OFF-NOT: "-fruntime-trampoline"

program dummy
end program
