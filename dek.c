#include "dek.h"
#include <stdio.h>
#include <stdlib.h>

Deque *deque_create(void)
{
    Deque *d = malloc(sizeof(Deque));
    if (d == NULL) return NULL;

    d->head = NULL;
    d->tail = NULL;
    return d;
}
//присоединить сущ узел к началу дека
void deque_put_front(Deque *d, Node *n)
{
    if (d == NULL || n == NULL) return;

    n->prev = NULL;
    n->next = d->head;

    if (d->head != NULL)
        d->head->prev = n;
    else
        d->tail = n;

    d->head = n;
}

void deque_put_back(Deque *d, Node *n)
{
    if (d == NULL || n == NULL) return;

    n->prev = d->tail;
    n->next = NULL;

    if (d->tail != NULL)
        d->tail->next = n;
    else
        d->head = n;

    d->tail = n;
}
//отсоединить первый узел но не удалять его из памяти
Node *deque_take_front(Deque *d)
{
    if (d == NULL || d->head == NULL) return NULL;

    Node *n = d->head;
    d->head = n->next;

    if (d->head != NULL)
        d->head->prev = NULL;
    else
        d->tail = NULL;

    n->prev = NULL;
    n->next = NULL;
    return n;
}

Node *deque_take_back(Deque *d)
{
    if (d == NULL || d->tail == NULL) return NULL;

    Node *n = d->tail;
    d->tail = n->prev;

    if (d->tail != NULL)
        d->tail->next = NULL;
    else
        d->head = NULL;

    n->prev = NULL;
    n->next = NULL;
    return n;
}
//добавить новое число(создается новый узел)
int deque_push_front(Deque *d, int value)
{
    if (d == NULL) return 1;

    Node *n = malloc(sizeof(Node));
    if (n == NULL) return 1;

    n->value = value;
    deque_put_front(d, n);
    return 0;
}

int deque_push_back(Deque *d, int value)
{
    if (d == NULL) return 1;

    Node *n = malloc(sizeof(Node));
    if (n == NULL) return 1;

    n->value = value;
    deque_put_back(d, n);
    return 0;
}

int deque_pop_front(Deque *d, int *value)
{
    Node *n = deque_take_front(d);
    if (n == NULL) return 1;

    if (value != NULL)
        *value = n->value;

    free(n);
    return 0;
}

int deque_pop_back(Deque *d, int *value)
{
    Node *n = deque_take_back(d);
    if (n == NULL) return 1;

    if (value != NULL)
        *value = n->value;

    free(n);
    return 0;
}

void deque_free(Deque *d)
{
    if (d == NULL) return;

    while (deque_pop_front(d, NULL) == 0) {
        
    }

    free(d);
}

int deque_is_empty(const Deque *d)
{
    return d == NULL || d->head == NULL;
}

void deque_print(const Deque *d)
{
    if (d == NULL) return;

    for (const Node *cur = d->head; cur != NULL; cur = cur->next) {
        printf("%d ", cur->value);
    }
    printf("\n");
}