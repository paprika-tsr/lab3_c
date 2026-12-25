#include "sort.h"
#include <stddef.h>


void bubble_sort_deque(Deque *d)
{
    if (deque_is_empty(d)) return;

    Deque temp = {0};
    int swapped;

    do {
        swapped = 0;
        Node *held = deque_take_front(d);
        Node *next;

        while ((next = deque_take_front(d)) != NULL) {
            if (held->value > next->value) {
                deque_put_back(&temp, next);
                swapped = 1;
            } else {
                deque_put_back(&temp, held);
                held = next;
            }
        }

        deque_put_back(&temp, held);


        while ((next = deque_take_front(&temp)) != NULL) {
            deque_put_back(d, next);
        }

    } while (swapped);
}


static void split_half(Deque *d, Deque *before)
{
    Deque leaves = {0};
    Node *node;
    while ((node = deque_take_back(d)) != NULL) {
        deque_put_front(&leaves, node);
        node = deque_take_front(d);
        if (node == NULL) break;
        deque_put_back(before, node);
    }
    *d = leaves;
}

static Node *find_left(const Deque *before, const Deque *after)
{
    Node *child = after->head;
    for (const Node *p = before->head; p != NULL && child != NULL; p = p->next)
        child = child->next;
    return child;
}

static void sift_down(Deque *after, Deque *before, Node *current)
{
    Node *boundary = deque_take_back(before);
    deque_put_back(before, boundary);

    while (1) {
        Node *left = find_left(before, after);
        if (left == NULL) break;
        Node *right = left->next;
        Node *winner = left;
        if (right != NULL && right->value > left->value)
            winner = right;
        if (winner->value <= current->value) break;

        Deque skipped = {0};
        Node *node;
        while ((node = deque_take_front(after)) != left)
            deque_put_back(&skipped, node);

        if (winner == right)
            winner = deque_take_front(after);

        deque_put_back(before, winner);
        while ((node = deque_take_front(&skipped)) != NULL)
            deque_put_back(before, node);
        if (winner == right)
            deque_put_back(before, left);
    }

    deque_put_front(after, current);

    if (boundary == NULL) {
        Node *node;
        while ((node = deque_take_front(after)) != NULL)
            deque_put_back(before, node);
        *after = *before;
        *before = (Deque){0};
    } else {
        Node *node;
        while ((node = deque_take_back(before)) != boundary)
            deque_put_front(after, node);
        deque_put_back(before, boundary);
    }
}

static void build_heap(Deque *d)
{
    Deque before = {0};
    Node *current;
    split_half(d, &before);
    while ((current = deque_take_back(&before)) != NULL)
        sift_down(d, &before, current);
}

void heap_sort_deque(Deque *d)
{
    if (deque_is_empty(d)) return;

    Deque before = {0};
    Deque sorted = {0};
    Node *maximum;
    build_heap(d);

    while ((maximum = deque_take_front(d)) != NULL) {
        deque_put_front(&sorted, maximum);
        Node *last = deque_take_back(d);
        if (last != NULL)
            sift_down(d, &before, last);
    }
    *d = sorted;
}
