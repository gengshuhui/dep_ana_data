#include <stdio.h>
#include "../libs/libp1/libp1.h"
#include "../libs/libp2/libp2.h"

int main(void) {
    printf("=== Program p2 starting ===\n");
    f_libp1_1();
    f_libp1_4();
    f_libp2_1();
    f_libp2_3();
    printf("=== Program p2 finished ===\n");
    return 0;
}
