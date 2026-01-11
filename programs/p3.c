#include <stdio.h>
#include "../libs/libp1/libp1.h"
#include "../libs/libp2/libp2.h"
#include "../libs/libp3/libp3.h"

int main(void) {
    printf("=== Program p3 starting ===\n");
    f_libp1_3();
    f_libp2_5();
    f_libp3_1();
    f_libp3_4();
    printf("=== Program p3 finished ===\n");
    return 0;
}
