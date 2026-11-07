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

int search(t_ordered_list* lista, int x, int *index) {
    int inicio = 0;
    int fim = lista->n;
    while (inicio < fim) {
        int meio = (inicio + fim) / 2;
        if (lista->items[meio] < x) {
            inicio = meio + 1;
        } else {
            fim = meio;
        }
    }
    *index = inicio;
    return inicio < lista->n && lista->items[inicio] == x;
}

int insert(t_ordered_list* lista, int x) {
    if (is_full(lista)) {
        // o realloc devolve NULL se falhar, e guardar direto em items perderia o vetor antigo
        int *novos_items = realloc(lista->items, sizeof(int) * lista->max * 2);
        if (novos_items == NULL) {
            return 0;
        }
        lista->items = novos_items;
        lista->max *= 2;
        printf("debug: cresceu para %d\n", lista->max);
    }
    int inicio = 0;
    int fim = lista->n;
    while (inicio < fim) {
        int meio = (inicio + fim) / 2;
        if (lista->items[meio] < x) {
            inicio = meio + 1;
        } else {
            fim = meio;
        }
    }
    for (int i = lista->n; i > inicio; i--) {
        lista->items[i] = lista->items[i - 1];
    }
    lista->items[inicio] = x;
    lista->n++;
    return 1;
}

int get(t_ordered_list* lista, int index, int *x) {
    if (index < 0 || index >= lista->n) {
        return 0;
    }
    *x = lista->items[index];
    return 1;
}

int get_min(t_ordered_list* lista, int *x) {
    return get(lista, 0, x);
}

int get_max(t_ordered_list* lista, int *x) {
    return get(lista, lista->n - 1, x);
}

int remove_at(t_ordered_list* lista, int index, int *x) {
    if (!get(lista, index, x)) {
        return 0;
    }
    for (int i = index + 1; i < lista->n; i++) {
        lista->items[i - 1] = lista->items[i];
    }
    lista->n--;
    return 1;
}

int remove_value(t_ordered_list* lista, int x) {
    int index;
    int removido;
    if (!search(lista, x, &index)) {
        return 0;
    }
    return remove_at(lista, index, &removido);
}

void print_list(t_ordered_list* lista) {
    printf("[");
    for (int i = 0; i < lista->n; i++) {
        printf(i == 0 ? "%d" : ", %d", lista->items[i]);
    }
    printf("]\n");
}
