#include "stack.h"
#include <stdio.h>

void checkEmpty(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
    } else {
        printf("Stack is not empty\n");
    }
}

void testPushPop(Stack *s) {
    printf("\nPushing 10, 20, 30\n");
    push(s, 10);
    push(s, 20);
    push(s, 30);
    checkEmpty(s);

    printf("\nPopping everything (should come out in reverse order: 30, 20, 10)\n");
    printf("%d\n", pop(s));
    printf("%d\n", pop(s));
    printf("%d\n", pop(s));
}

void testGrowth(Stack *s) {
    printf("\nPushing 10 numbers to make the array grow past its starting capacity\n");
    for (int i = 0; i < 10; i++) {
        push(s, i);
    }

    printf("\nPopping all of them back out:\n");
    while (!isEmpty(s)) {
        printf("%d\n", pop(s));
    }
}

void testTwoStacks(void) {
    Stack a, b;
    init(&a);
    init(&b);

    push(&a, 10);
    push(&b, 99);

    printf("\nTwo stacks, popping from each:\n");
    printf("a: %d (expected 10)\n", pop(&a));
    printf("b: %d (expected 99)\n", pop(&b));

    destroy(&a);
    destroy(&b);
}

int main(void) {
    Stack s;
    init(&s);

    checkEmpty(&s);
    testPushPop(&s);
    testGrowth(&s);

    destroy(&s);

    testTwoStacks();

    return 0;
}
