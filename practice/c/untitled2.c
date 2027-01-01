#include <stdio.h>

int W(int n) {
    if (n % 2 == 0)
        return (n / 2) + n * n;
    else
        return (n - 5) * n;
}

void tabulate(int a, int b, int tab[]) {
    int k = 0;
    for (int n = a; n <= b; n++) {
        tab[k++] = n;
        tab[k++] = W(n);
    }
}

int main(void) {
    int a, b;

    printf("Enter range <a b>: ");
    scanf("%d %d", &a, &b);

    int count = b - a + 1;
    int tab[count * 2];

    tabulate(a, b, tab);

    for (int i = 0; i < count * 2; i += 2) {
        printf("%d\t%d\n", tab[i], tab[i + 1]);
    }

    return 0;
}
