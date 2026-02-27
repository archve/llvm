// RUN: %clang_cc1 -fsyntax-only -verify %s

int ab[7]; // expected-note {{'ab' declared here}} \
           // expected-note {{class template declared here}}
int[(int)(abc<>)]; // expected-error {{use of undeclared identifier 'abc'}} \
                   // expected-error {{'ab' is expected to be a non-type template, but instantiated to a class template}} \
                   // expected-error {{expected unqualified-id}}

int[(int)(undefined_name<>)]; // expected-error {{use of undeclared identifier 'undefined_name'}} \
                              // expected-error {{expected unqualified-id}}

int[(int)(<>)]; // expected-error 3 {{expected expression}} \
                // expected-error {{expected unqualified-id}}

int[(int)(123<>)]; // expected-error 2 {{expected expression}} \
                   // expected-error {{expected unqualified-id}}
