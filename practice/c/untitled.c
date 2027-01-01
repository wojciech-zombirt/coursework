#include <stdio.h>

int main(void) {
   char name[8][50];
    char address[8][50];
    int phone_number[8][50];

    for (int i = 0; i < 8; i++) {

        printf("Enter name of student number [%d]: ", i+1);
        scanf("%s", name[i]);

        printf("Enter address of %s: ", i+1, name[i]);
        scanf("%s",address[i]);

        printf("Enter phone number of student number %d, %d : ", i+1, name[i]);
        scanf("%s", phone_number[i]);
    }





    return 0;
}