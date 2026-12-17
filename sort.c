#include "sort.h"
#include <stddef.h>


void swap_adjacent(Deque *d, Node *a, Node *b) {
    if (!d || !a || !b || a->next != b) return;

    Node *prev_a = a->prev;
    Node *next_b = b->next;

    if (prev_a) prev_a->next = b;
    else d->head = b;

    b->prev = prev_a;
    b->next = a;

    a->prev = b;
    a->next = next_b;

    if (next_b) next_b->prev = a;
    else d->tail = a;
}

Node* get_node_by_index(Deque *d, int index) {
    if (!d || index < 0 || index >= d->size) return NULL;
    Node *cur = d->head;
    for (int i = 0; i < index; i++) {
        cur = cur->next;
    }
    return cur;
}

void swap_nodes(Deque *d, Node *a, Node *b) {
    if (!d || !a || !b || a == b) return;
    if (a->next == b) { swap_adjacent(d, a, b); return; }
    if (b->next == a) { swap_adjacent(d, b, a); return; }

    Node *a_prev = a->prev, *a_next = a->next;
    Node *b_prev = b->prev, *b_next = b->next;

    if (a_prev) a_prev->next = b; else d->head = b;
    if (a_next) a_next->prev = b; else d->tail = b;

    if (b_prev) b_prev->next = a; else d->head = a;
    if (b_next) b_next->prev = a; else d->tail = a;

    a->prev = b_prev; a->next = b_next;
    b->prev = a_prev; b->next = a_next;
}


void bubble_sort_deque(Deque *d) {
    if (!d || d->size < 2) return;
    
    int swapped;
    do {
        swapped = 0;
        Node *cur = d->head;
        
        while (cur && cur->next) {
            if (cur->value > cur->next->value) {
                swap_adjacent(d, cur, cur->next);
                swapped = 1;
            } else {
                cur = cur->next;
            }
        }
    } while (swapped);
}



void sift_down(Deque *d, int i, int n) {
    int largest, left, right;
    Node *node_i, *node_l, *node_r, *node_largest, *node_target;

    while (1) {
        if (n < 2 || i > (n - 2) / 2) {
            break;
        }

        left = 2 * i + 1;
        right = left + 1;
        largest = i;

        node_i = get_node_by_index(d, i);
        node_l = get_node_by_index(d, left);

        if (node_i && node_l && node_l->value > node_i->value) {
            largest = left;
        }

        if (right < n) {
            node_r = get_node_by_index(d, right);
            node_largest = get_node_by_index(d, largest);
            if (node_r && node_largest && node_r->value > node_largest->value) {
                largest = right;
            }
        }

        if (largest != i) {
            node_target = get_node_by_index(d, largest);
            swap_nodes(d, node_i, node_target);
            i = largest;
        } else {
            break;
        }
    }
}

void heap_sort_deque(Deque *d) {
    if (!d || d->size < 2) return;
    int n = d->size;

    for (int i = n / 2 - 1; i >= 0; i--) {
        sift_down(d, i, n);
    }

    for (int i = n - 1; i > 0; i--) {
        Node *root = get_node_by_index(d, 0);
        Node *last = get_node_by_index(d, i);
        swap_nodes(d, root, last);
        
        sift_down(d, 0, i);
    }
}