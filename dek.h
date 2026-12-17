#ifndef DEK_H
#define DEK_H

typedef struct Node {
    int value;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} Deque;

Deque *deque_create(void);
void deque_free(Deque*);

void deque_push_back(Deque*, int value);
void deque_push_front(Deque*, int value);
int deque_pop_back(Deque*);
int deque_pop_front(Deque*);

int deque_is_empty(const Deque*);
int deque_size(const Deque*);

void deque_print(const Deque*);
void deque_print_indexed(const Deque*);
int deque_edit(Deque*, int index, int value);

#endif