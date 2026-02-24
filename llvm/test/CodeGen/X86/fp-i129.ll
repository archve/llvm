; RUN: llc < %s -mtriple=i686-unknown-unknown | FileCheck %s --check-prefixes=CHECK,X86
; RUN: llc < %s -mtriple=x86_64-unknown-unknown | FileCheck %s --check-prefixes=CHECK,X64

; On i686, these are expanded inline. On x86_64 with MaxLargeFPConvertBitWidthSupported=256,
; i129 is promoted to i256 and uses __fix*oi / __float*oi libcalls.
define i129 @fptosi_float(float %a) nounwind {
; X86-LABEL: fptosi_float:
; X86-NOT:     __fixsfoi
;
; X64-LABEL: fptosi_float:
; X64:         callq __fixsfoi@PLT
  %res = fptosi float %a to i129
  ret i129 %res
}

define i129 @fptosi_double(double %a) nounwind {
; X86-LABEL: fptosi_double:
; X86-NOT:     __fixdfoi
;
; X64-LABEL: fptosi_double:
; X64:         callq __fixdfoi@PLT
  %res = fptosi double %a to i129
  ret i129 %res
}

define i129 @fptosi_fp128(fp128 %a) nounwind {
; X86-LABEL: fptosi_fp128:
; X86-NOT:     __fixtfoi
;
; X64-LABEL: fptosi_fp128:
; X64:         callq __fixtfoi@PLT
  %res = fptosi fp128 %a to i129
  ret i129 %res
}

define i129 @fptoui_float(float %a) nounwind {
; X86-LABEL: fptoui_float:
; X86-NOT:     __fixunssfoi
;
; X64-LABEL: fptoui_float:
; X64:         callq __fixunssfoi@PLT
  %res = fptoui float %a to i129
  ret i129 %res
}

define i129 @fptoui_double(double %a) nounwind {
; X86-LABEL: fptoui_double:
; X86-NOT:     __fixunsdfoi
;
; X64-LABEL: fptoui_double:
; X64:         callq __fixunsdfoi@PLT
  %res = fptoui double %a to i129
  ret i129 %res
}

define i129 @fptoui_fp128(fp128 %a) nounwind {
; X86-LABEL: fptoui_fp128:
; X86-NOT:     __fixunstfoi
;
; X64-LABEL: fptoui_fp128:
; X64:         callq __fixunstfoi@PLT
  %res = fptoui fp128 %a to i129
  ret i129 %res
}

define float @sitofp_float(i129 %a) nounwind {
; X86-LABEL: sitofp_float:
; X86-NOT:     __floatoisf
;
; X64-LABEL: sitofp_float:
; X64:         callq __floatoisf@PLT
  %res = sitofp i129 %a to float
  ret float %res
}

define double @sitofp_double(i129 %a) nounwind {
; X86-LABEL: sitofp_double:
; X86-NOT:     __floatoidf
;
; X64-LABEL: sitofp_double:
; X64:         callq __floatoidf@PLT
  %res = sitofp i129 %a to double
  ret double %res
}

define fp128 @sitofp_fp128(i129 %a) nounwind {
; X86-LABEL: sitofp_fp128:
; X86-NOT:     __floatoitf
;
; X64-LABEL: sitofp_fp128:
; X64:         callq __floatoitf@PLT
  %res = sitofp i129 %a to fp128
  ret fp128 %res
}

define float @uitofp_float(i129 %a) nounwind {
; X86-LABEL: uitofp_float:
; X86-NOT:     __floatunoisf
;
; X64-LABEL: uitofp_float:
; X64:         callq __floatunoisf@PLT
  %res = uitofp i129 %a to float
  ret float %res
}

define double @uitofp_double(i129 %a) nounwind {
; X86-LABEL: uitofp_double:
; X86-NOT:     __floatunoidf
;
; X64-LABEL: uitofp_double:
; X64:         callq __floatunoidf@PLT
  %res = uitofp i129 %a to double
  ret double %res
}

define fp128 @uitofp_fp128(i129 %a) nounwind {
; X86-LABEL: uitofp_fp128:
; X86-NOT:     __floatunoitf
;
; X64-LABEL: uitofp_fp128:
; X64:         callq __floatunoitf@PLT
  %res = uitofp i129 %a to fp128
  ret fp128 %res
}

; i257 is wider than MaxLargeFPConvertBitWidthSupported=256, so the FP conversion
; is expanded inline. The inline expansion uses i256 multiply/shift libcalls.
define i257 @fptosi257_double(double %a) nounwind {
; X86-LABEL: fptosi257_double:
; X86-NOT:     __fixdfoi
;
; X64-LABEL: fptosi257_double:
; X64-NOT:     __fixdfoi
  %res = fptosi double %a to i257
  ret i257 %res
}

; half tests
define i257 @fptosi_half(half %a) nounwind {
; X86-LABEL: fptosi_half:
; X86: __extendhfsf2
;
; X64-LABEL: fptosi_half:
; X64: __extendhfsf2
  %res = fptosi half %a to i257
  ret i257 %res
}

define half @uitofp_half(i257 %a) nounwind {
; X86-LABEL: uitofp_half:
; X86: __truncsfhf2
;
; X64-LABEL: uitofp_half:
; X64: __truncsfhf2
  %res = uitofp i257 %a to half
  ret half %res
}

; x86_fp80 tests
define i257 @fptoui_x86_fp80(x86_fp80 %a) nounwind {
; CHECK-LABEL: fptoui_x86_fp80:
; CHECK: __extendxftf2
  %res = fptoui x86_fp80 %a to i257
  ret i257 %res
}

define x86_fp80 @sitofp_x86_fp80(i257 %a) nounwind {
; CHECK-LABEL: sitofp_x86_fp80:
; CHECK: __trunctfxf2
  %res = sitofp i257 %a to x86_fp80
  ret x86_fp80 %res
}
