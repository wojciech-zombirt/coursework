#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int generation;
    int numbers[100];
    int bins[11]= {0};

    srand(time(NULL));

    printf("Pick how many values you want to generate 1-100: ");
    scanf("%d", &generation);

    if (generation < 1 || generation > 100) {
        printf("Number must be between 1 and 100\n");
        return 1;
    }
    // generate + store
    for (int i = 0; i < generation; i++) {
        numbers[i] = rand() % 101;   // 0–100
        printf("%d\n", numbers[i]);
    }
    for (int i = 0; i < generation; i++) {
        int x = numbers[i];

        if (x==100)bins[10]++;
        else bins[x/10]++;
    }
    printf("\nHISTOGRAM:\n");

    for (int b = 0; b < 11; b++) {
        if (b == 10) printf("  100 | ");
        else printf("%2d-%2d | ", b*10, b*10 + 9);

        for (int s = 0; s < bins[b]; s++) printf("*");
        printf(" (%d)\n", bins[b]);
    }
    return 0;
}
