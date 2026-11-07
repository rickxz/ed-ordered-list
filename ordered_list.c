// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include<stdlib.h>
#include"ordered_list.h"

t_ordered_list* create_ordered_list(int max) {
    if (max < 1) {
        return NULL;
    }
    t_ordered_list *lista = malloc(sizeof(t_ordered_list));
    if (lista == NULL) {
        return NULL;
    }
    lista->items = malloc(sizeof(int) * max);
    if (lista->items == NULL) {
        free(lista);
        return NULL;
    }
    lista->max = max;
    lista->n = 0;
    return lista;
}

void destroy_ordered_list(t_ordered_list* lista) {
    free(lista->items);
    free(lista);
}

void clear(t_ordered_list* lista) {
    lista->n = 0;
}

int size(t_ordered_list* lista) {
    return lista->n;
}

int capacity(t_ordered_list* lista) {
    return lista->max;
}

int is_empty(t_ordered_list* lista) {
    return lista->n == 0;
}

int is_full(t_ordered_list* lista) {
    return lista->n == lista->max;
}
