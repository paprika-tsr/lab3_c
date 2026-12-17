#include "dek.h"
#include <stdio.h>
#include <stdlib.h>

Deque *deque_create(void) {
    Deque *d = malloc(sizeof(Deque));
    if (!d) return NULL;
    d->head = d->tail = NULL;
    d->size = 0;
    return d;
}

void deque_free(Deque *d) {
    if (!d) return;
    Node *cur = d->head;
    while (cur) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    free(d);
}

void deque_push_back(Deque *d, int value) {
    if (!d) return;
    Node *n = malloc(sizeof(Node));
    if (!n) return; 
    n->value = value;
    n->prev = d->tail;
    n->next = NULL;

    if (d->tail) d->tail->next = n;
    else         d->head = n;
    d->tail = n;
    d->size++;
}

void deque_push_front(Deque *d, int value) {
    if (!d) return;
    Node *n = malloc(sizeof(Node));
    if (!n) return;
    n->value = value;
    n->next = d->head;
    n->prev = NULL;

    if (d->head) d->head->prev = n;
    else         d->tail = n;
    d->head = n;
    d->size++;
}

int deque_pop_back(Deque *d) {
    if (!d || !d->tail) return 0;
    Node *n = d->tail;
    int v = n->value;
    
    d->tail = n->prev;
    if (d->tail) d->tail->next = NULL;
    else         d->head = NULL;
    
    free(n);
    d->size--;
    return v;
}

int deque_pop_front(Deque *d) {
    if (!d || !d->head) return 0;
    Node *n = d->head;
    int v = n->value;
    
    d->head = n->next;
    if (d->head) d->head->prev = NULL;
    else         d->tail = NULL;
    
    free(n);
    d->size--;
    return v;
}

int deque_is_empty(const Deque *d) {
    return !d || d->size == 0;
}

int deque_size(const Deque *d) {
    return d ? d->size : 0;
}

void deque_print(const Deque *d) {
    if (!d) return;
    for (Node *cur = d->head; cur; cur = cur->next)
        printf("%d ", cur->value);
    printf("\n");
}

void deque_print_indexed(const Deque *d) {
    if (!d || !d->head) {
        printf("(ряд пуст)\n");
        return;
    }

    int i = 0;
    Node *cur = d->head;
    while (cur) {
        printf("[%d] %d", i, cur->value);
        if (cur->next) {
            printf("  ");
        }
        cur = cur->next;
        i++;
    }
    printf("\n");
}

int deque_edit(Deque *d, int index, int new_value) {
    if (!d || index < 0 || index >= d->size) {
        return 0;
    }

    Node *cur = d->head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    cur->value = new_value;
    return 1;
}