! RUN: %python %S/test_errors.py %s %flang_fc1 -pedantic -Werror

program p
  implicit none
  integer, parameter :: k = 3
  !PORTABILITY: A namelist group object 'k' must not be a PARAMETER [-Wnamelist-parameter]
  namelist /g/ k
end program
