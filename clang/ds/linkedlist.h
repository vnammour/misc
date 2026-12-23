/* Thu Nov 26 10:50:28 AM IST 2026 */
/* By: vnammour */
#ifndef LINKEDLIST_H
#define LINKEDLIST_H
struct LLNode;
#ifndef LL_DATA_TYPE
#define LL_DATA_TYPE int
#endif
typedef LL_DATA_TYPE LLType;
typedef struct LLNode {
    int key;
    LLType data;
    struct LLNode *next;
} LLNode;
#include <stdbool.h>
LLNode *ll_push_front(LLNode *head, int key, LLType data);
LLNode *ll_push_back(LLNode *head, int key, LLType data);
bool ll_pluck(LLNode **head, int key, LLType *out_data);
void ll_free(LLNode **head, void (*free_data)(LLType data));
void ll_print(const LLNode *head, void (*print_data)(LLType data));
#endif
#ifdef LINKEDLIST_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>
LLNode *ll_push_front(LLNode *head, int key, LLType data) {
    LLNode *n = malloc(sizeof *n);
    if (!n) return head;
    n->key = key, n->data = data, n->next = head;
    return n;
}
LLNode *ll_push_back(LLNode *head, int key, LLType data) {
    LLNode *n = malloc(sizeof *n);
    if (!n) return head;
    n->key = key, n->data = data, n->next = NULL;
    if (!head) return n;
    LLNode *curr = head;
    while (curr->next) curr = curr->next;
    curr->next = n;
    return head;
}
/*LLNode ll_push_back(LLNode **head, int key, LLType data) {
    if (!head) return;
    LLNode *n = malloc(sizeof *n);
    if (!n) return;
    n->key = key, n->data = data, n->next = NULL;
    while (*head) head = &(*head)->next;
    *head = n;
}*/
bool ll_pluck(LLNode **head, int key, LLType *out_data) {
    if (!head) return false;
    LLNode **curr = head;
    while (*curr != NULL) {
        if ((*curr)->key == key) {
            LLNode *target = *curr;
            *curr = (*curr)->next;
            if (out_data != 0) *out_data = target->data;
            free(target);
            return true;
        }
        curr = &(*curr)->next;
    }
    return false;
}
void ll_free(LLNode **head, void (*free_data)(LLType data)) {
    if (!head) return;
    LLNode *curr = *head;
    while (curr) {
        LLNode *next = curr->next;
        if (free_data != NULL) free_data(curr->data);
        free(curr);
        curr = next;
    }
    *head = NULL;
}
// Above, I avoid updating *head each iteration, and just once at end.
/*void ll_free(LLNode **head, void (*free_data)(LLType data)) {
    if (!head) return;
    while (*head != NULL) {
        LLNode *next = (*head)->next;
        if (free_data != NULL) free_data((*head)->data);
        free(*head);
        *head = next;
    }
}*/
void ll_print(const LLNode *head, void (*print_data)(LLType data)) {
    for (; head != 0; head = head->next) {
        if (print_data != NULL) {
            printf("[%d: (", head->key);
            print_data(head->data);
            printf(")]->");
        } else {
            printf("[%d]->", head->key);
        }
    }
    printf("nil\n");
}
#endif
/*
 * if data is composite, I will need operators ==, <, >, <=, >= defined for data type.
 * Hence I choose to include "int key" as a member of the LLNode struct to ease such
 * search operations.
 */
