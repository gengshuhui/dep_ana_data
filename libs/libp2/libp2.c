#include "libp2.h"
#include <stdio.h>
#include "../libp4/libp4.h"

void f_libp2_1(void) {
    printf("libp2: f_libp2_1 called\n");
}

void f_libp2_2(void) {
    printf("libp2: f_libp2_2 called\n");
}

void f_libp2_3(void) {
    printf("libp2: f_libp2_3 called, calling libp4 functions\n");
    f_libp4_1();
    f_libp4_2();
}

void f_libp2_4(void) {
    printf("libp2: f_libp2_4 called\n");
}

void f_libp2_5(void) {
    printf("libp2: f_libp2_5 called, calling libp4 functions\n");
    f_libp4_5();
}

void f_libp2_6(void) {
    printf("libp2: f_libp2_6 called\n");
}

void f_libp2_7(void) {
    printf("libp2: f_libp2_7 called, calling libp4 functions\n");
    f_libp4_6();
    f_libp4_7();
}

void f_libp2_8(void) {
    printf("libp2: f_libp2_8 called\n");
}

void f_libp2_9(void) {
    printf("libp2: f_libp2_9 called, calling libp4 functions\n");
    f_libp4_9();
}

void f_libp2_10(void) {
    printf("libp2: f_libp2_10 called\n");
}
