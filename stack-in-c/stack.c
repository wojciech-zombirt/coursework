#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

void init(Stack* s){
    s->capacity = 4;
    s->array = malloc(s->capacity * sizeof(int));

    if (s->array == NULL){
        printf("error failed to allocate memory for stack\n");
        exit(1);
    }
    s->count = 0;
}

void destroy(Stack* s){
    free(s->array);
    s->array = NULL;
}

void push(Stack* s, int element){
    if (s->count < s->capacity){
        s->array[s->count] = element;
        s->count++;
    }
    else{
        s->capacity = s->capacity * 2;
        s->array = realloc(s->array, s->capacity * sizeof(int));

        if (s->array == NULL){
            printf("error failed to allocate memory for stack\n");
            exit(1);
        }
        s->array[s->count] = element;
        s->count++;
    }
}

int pop(Stack* s){
    if (s->count == 0){
        printf("stack empty");
        exit(1);
    }
    else{
        s->count--;
        return s->array[s->count];
    }
}

bool isEmpty(const Stack* s){
    return s->count == 0;
}
