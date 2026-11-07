// Herick Victor Rodrigues | SC3038904
/*
Perguntas

1. Quais são os pontos fortes e fracos de uma lista ordenada? Justifique.

O ponto forte principal é que como a lista está sempre ordenada, a busca pode ser realizada em O(log N) por meio de busca binária. O ponto fraco é o custo de manter a ordem, visto que no INSERT a posição de inserção deve ser encontrada por meio de busca binária, e inserir no começo/meio da lista requer a realocação de todos os elementos, o que significa que para inserção temos uma operação O(log N) + O(N), o que torna a complexidade de tempo geral da inserção O(N).

2. Qual estratégia foi usada para aumentar a memória quando o usuário insere mais itens do que o espaço alocado?

Quando a lista enche, defini um fator de crescimento para dobrar o tamanho da lista. Nesse caso, escolhi dobrar porque é a implementação usada em outras linguagens de programação (como Java se não me engano) e também porque a complexidade amortizada da inserção em relação ao crescimento fica O(1). O realloc copia os N elementos, que é uma operação O(N), mas como a capacidade dobra ele só acontece depois de N novas inserções, então o custo da cópia dividido entre essas inserções é constante. Se crescêssemos de 1 em 1, toda inserção com a lista cheia copiaria a lista inteira e o custo do crescimento por inserção seria O(N).
*/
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
    }
    int index;
    search(lista, x, &index);
    for (int i = lista->n; i > index; i--) {
        lista->items[i] = lista->items[i - 1];
    }
    lista->items[index] = x;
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
