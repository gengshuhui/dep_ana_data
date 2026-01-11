#include "libp1.h"
#include <stdio.h>
#include "../libp3/libp3.h"
#include "../libp5/libp5.h"

void f_libp1_1(void) {
    printf("libp1: f_libp1_1 called\n");
}

void f_libp1_2(void) {
    printf("libp1: f_libp1_2 called, calling libp3 functions\n");
    f_libp3_1();
    f_libp3_2();
}

void f_libp1_3(void) {
    printf("libp1: f_libp1_3 called\n");
}

void f_libp1_4(void) {
    printf("libp1: f_libp1_4 called, calling libp5 functions\n");
    f_libp5_1();
    f_libp5_3();
}

void f_libp1_5(void) {
    printf("libp1: f_libp1_5 called\n");
}

void f_libp1_6(void) {
    printf("libp1: f_libp1_6 called, calling libp3 functions\n");
    f_libp3_5();
}

void f_libp1_7(void) {
    printf("libp1: f_libp1_7 called\n");
}

void f_libp1_8(void) {
    printf("libp1: f_libp1_8 called, calling libp5 functions\n");
    f_libp5_7();
    f_libp5_8();
}

void f_libp1_9(void) {
    printf("libp1: f_libp1_9 called\n");
}

void f_libp1_10(void) {
    printf("libp1: f_libp1_10 called, calling libp3 and libp5 functions\n");
    f_libp3_10();
    f_libp5_10();
}
