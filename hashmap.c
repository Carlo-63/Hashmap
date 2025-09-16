#include "hashmap.h"
#include "node.h"
#include "hash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct HashMap {
    int size;
    Node **table;
};

HashMap *hashmap_create(int size) {
    HashMap *hashmap = (HashMap*) malloc(sizeof(HashMap)); 
    if (hashmap == NULL) {
        printf("Errore nella creazione dell'HashMap\n");
        return NULL;
    }

    hashmap->size = size;
    
    hashmap->table = (Node**) malloc(sizeof(Node*) * size);
    if (hashmap->table == NULL) {
        printf("Errore nella creazione dell'HashMap\n");
        free(hashmap);
        return NULL;
    }

    for (int i = 0; i < size; i++) {
        hashmap->table[i] = NULL;
    }

    return hashmap;
}

void hashmap_insert(HashMap *hashmap, char *key, void *value) {
    unsigned long index = hash(key) % hashmap->size;

    Node *current = hashmap->table[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    
    Node *node = node_create(key, value);

    if (hashmap->table[index] == NULL) {
        hashmap->table[index] = node;
        printf("Nodo inserito correttamente all'indice %ld\n", index);
        return;
    }

    node->next = hashmap->table[index];
    hashmap->table[index] = node;
    
    printf("Nodo inserito correttamente all'indice %ld\n", index);
}

void *hashmap_get(HashMap *hashmap, char *key) {
    unsigned long index = hash(key) % hashmap->size;
   
    if (hashmap->table[index] == NULL) {
        return NULL;
    }

    if (strcmp(hashmap->table[index]->key, key) == 0) {
        return hashmap->table[index]->value;
    }

    Node *current = hashmap->table[index];

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }

    return NULL;     
}

void hashmap_delete(HashMap *hashmap, char *key) {
    unsigned long index = hash(key) % hashmap->size;
    
    if (hashmap->table[index] == NULL) {
        printf("Nodo non presente\n");
        return;
    }

    if (hashmap->table[index]->next == NULL) {
        free(hashmap->table[index]->key);
        free(hashmap->table[index]);
       
        hashmap->table[index] = NULL;
        
        return; 
    }

    Node *current = hashmap->table[index];
    Node *prev = NULL;

    while (current != NULL) {
        if (strcmp(current->key, key) == 0) {
            if (prev == NULL) {
                hashmap->table[index] = current->next;
            }
            else {
                prev->next = current->next; 
            }

            free(current->key);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }

    printf("Nodo non presente\n");
}

void hashmap_free(HashMap *hashmap) {
    for (int i = 0; i < hashmap->size; i++) {
        if (hashmap->table[i] == NULL) continue;

        Node *current = hashmap->table[i];
        Node *temp;

        while (current != NULL) {
            temp = current->next;
            free(current->key);
            free(current);
            current = temp;
        } 
    }
    free(hashmap->table);
    free(hashmap);
}
