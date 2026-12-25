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
} Deque;

Deque *deque_create(void);
void deque_free(Deque*);

int deque_push_front(Deque*, int value);
int deque_push_back(Deque*, int value);
int deque_pop_front(Deque*, int *value);
int deque_pop_back(Deque*, int *value);


Node *deque_take_front(Deque*);
Node *deque_take_back(Deque*);
void deque_put_front(Deque*, Node*);
void deque_put_back(Deque*, Node*);

int deque_is_empty(const Deque*);
void deque_print(const Deque*);

#endif
