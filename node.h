#ifndef NODE_H
#define NODE_H

typedef struct Node {
    char *key;
    void *value;
    struct Node *next;
} Node;

Node *node_create(char*, void*);

#endif
