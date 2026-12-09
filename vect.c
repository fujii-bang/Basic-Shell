#include <stdlib.h>
#include <string.h>
#include "tokens-Linux-x86_64/vect.h"

struct vect {
  char **data;
  unsigned int size;
  unsigned int capacity;
};

vect_t *vect_new() {
  vect_t *v = malloc(sizeof(vect_t));
  if (v == NULL) return NULL;
  
  v->data = malloc(VECT_INITIAL_CAPACITY * sizeof(char *));
  if (v->data == NULL) {
    free(v);
    return NULL;
  }
  
  v->size = 0;
  v->capacity = VECT_INITIAL_CAPACITY;
  return v;
}

void vect_delete(vect_t *v) {
  if (v == NULL) return;
  
  for (unsigned int i = 0; i < v->size; i++) {
    free(v->data[i]);
  }
  free(v->data);
  free(v);
}

const char *vect_get(vect_t *v, unsigned int idx) {
  if (v == NULL || idx >= v->size) return NULL;
  return v->data[idx];
}

char *vect_get_copy(vect_t *v, unsigned int idx) {
  if (v == NULL || idx >= v->size) return NULL;
  return strdup(v->data[idx]);
}

void vect_set(vect_t *v, unsigned int idx, const char *elt) {
  if (v == NULL || idx >= v->size || elt == NULL) return;
  free(v->data[idx]);
  v->data[idx] = strdup(elt);
}

void vect_add(vect_t *v, const char *elt) {
  if (v == NULL || elt == NULL) return;
  
  if (v->size >= v->capacity) {
    unsigned int newCapacity = v->capacity * VECT_GROWTH_FACTOR;
    if (newCapacity > VECT_MAX_CAPACITY) newCapacity = VECT_MAX_CAPACITY;
    if (newCapacity == v->capacity) return; // Can't grow further
    
    char **newData = realloc(v->data, newCapacity * sizeof(char *));
    if (newData == NULL) return;
    
    v->data = newData;
    v->capacity = newCapacity;
  }
  
  v->data[v->size] = strdup(elt);
  if (v->data[v->size] != NULL) {
    v->size++;
  }
}

void vect_remove_last(vect_t *v) {
  if (v == NULL || v->size == 0) return;
  v->size--;
  free(v->data[v->size]);
}

unsigned int vect_size(vect_t *v) {
  if (v == NULL) return 0;
  return v->size;
}

unsigned int vect_current_capacity(vect_t *v) {
  if (v == NULL) return 0;
  return v->capacity;
}
