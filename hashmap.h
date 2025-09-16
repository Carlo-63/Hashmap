#ifndef HASHMAP_H
#define HASHMAP_H

typedef struct HashMap HashMap;

HashMap *hashmap_create(int);

void hashmap_insert(HashMap*, char*, void*);
void *hashmap_get(HashMap*, char*);
void hashmap_delete(HashMap*, char*);
void hashmap_free(HashMap*);

#endif
