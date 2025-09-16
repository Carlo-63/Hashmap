#include "node.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Node *node_create(char *key, void *value) {
    Node *node = (Node*) malloc(sizeof(Node));
    if (node == NULL) {
        printf("Errore nella creazione del nodo\n");
        return NULL;
    }

    node->key = malloc(strlen(key) + 1);
    if (node->key == NULL) {
        printf("Errore nella creazione del nodo\n");
        free(node);
        return NULL;
    }

    strcpy(node->key, key);
    node->value = value;
    node->next = NULL;

    return node;
}
