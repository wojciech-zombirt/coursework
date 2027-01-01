#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
// Write a program that rolls two six-sided dice (values 1–6), adds them, and builds a histogram of the sum. rolls 200 times
int main(void) {
    int dice1, dice2;
    int sum, his[3];
    srand(time(NULL));
    for (int i = 1; i <= 200 ; i++) {
        dice1 = rand() % 6 + 1;
        dice2 = rand() % 6 + 1;
        sum = dice1 + dice2;
    }
    if (sum < 5) {
        his[0]++;
    }
    else if (sum < 9) {
        his[1]++;
    }
    else if (sum < 10) {
        his[2]++;
    }
    printf("first bin %d \n", his[0]);
    printf("second bin %d \n", his[1]);
    printf("third bin %d \n", his[2]);


    return 0;
}
