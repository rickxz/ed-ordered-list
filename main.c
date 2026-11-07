// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include<stdlib.h>
#include"ordered_list.h"

int falhas = 0;

void check(const char *nome, int condicao) {
    if (!condicao) {
        falhas++;
    }
    printf("[%s] %s\n", condicao ? "ok" : "FALHOU", nome);
}

int is_sorted(t_ordered_list* lista) {
    int anterior;
    int atual;
    for (int i = 1; i < size(lista); i++) {
        get(lista, i - 1, &anterior);
        get(lista, i, &atual);
        if (anterior > atual) {
            return 0;
        }
    }
    return 1;
}

void test_create() {
    t_ordered_list *lista = create_ordered_list(4);
    check("cria a lista vazia", lista != NULL && is_empty(lista) && size(lista) == 0);
    check("guarda o tamanho inicial", capacity(lista) == 4 && !is_full(lista));
    destroy_ordered_list(lista);
    check("tamanho inválido não cria", create_ordered_list(0) == NULL && create_ordered_list(-3) == NULL);
}

void test_insert() {
    t_ordered_list *lista = create_ordered_list(10);
    int valores[] = {50, 10, 40, 20, 30};
    for (int i = 0; i < 5; i++) {
        insert(lista, valores[i]);
    }
    print_list(lista);
    check("insere em ordem", is_sorted(lista) && size(lista) == 5);

    int x;
    check("menor ficou na frente", get(lista, 0, &x) && x == 10);
    check("maior ficou no fim", get(lista, 4, &x) && x == 50);
    destroy_ordered_list(lista);
}

void test_growth() {
    t_ordered_list *lista = create_ordered_list(2);
    int inseriu_todos = 1;
    for (int i = 0; i < 1000; i++) {
        inseriu_todos = inseriu_todos && insert(lista, (i * 7919) % 1009);
    }
    check("insere mais do que o tamanho inicial", inseriu_todos && size(lista) == 1000);
    check("continua ordenada depois de crescer", is_sorted(lista));
    check("capacidade dobrou a cada vez", capacity(lista) == 1024);
    destroy_ordered_list(lista);
}

void test_search() {
    t_ordered_list *lista = create_ordered_list(4);
    int valores[] = {5, 3, 8, 3, 9};
    for (int i = 0; i < 5; i++) {
        insert(lista, valores[i]);
    }
    print_list(lista);

    int index;
    check("acha o primeiro repetido", search(lista, 3, &index) && index == 0);
    check("acha valor único", search(lista, 8, &index) && index == 3);
    check("não acha valor ausente", !search(lista, 7, &index));
    check("index indica onde o ausente entraria", index == 3);
    destroy_ordered_list(lista);

    lista = create_ordered_list(1);
    check("não acha em lista vazia", !search(lista, 1, &index) && index == 0);
    destroy_ordered_list(lista);
}

void test_remove() {
    t_ordered_list *lista = create_ordered_list(4);
    int valores[] = {5, 3, 8, 3, 9, 1};
    for (int i = 0; i < 6; i++) {
        insert(lista, valores[i]);
    }
    print_list(lista);

    int x;
    check("remove_value tira um repetido", remove_value(lista, 3) && size(lista) == 5);
    check("remove_value de ausente falha", !remove_value(lista, 42) && size(lista) == 5);
    check("remove_at devolve o item", remove_at(lista, 1, &x) && x == 3);
    check("remove_at inválido falha", !remove_at(lista, 10, &x) && !remove_at(lista, -1, &x));
    check("remove o primeiro", remove_at(lista, 0, &x) && x == 1);
    check("remove o último", remove_at(lista, size(lista) - 1, &x) && x == 9);
    print_list(lista);
    check("sobraram o 5 e o 8", size(lista) == 2 && get_min(lista, &x) && x == 5 && get_max(lista, &x) && x == 8);
    destroy_ordered_list(lista);
}

void test_empty() {
    t_ordered_list *lista = create_ordered_list(1);
    int x;
    check("get_min de lista vazia falha", !get_min(lista, &x));
    check("get_max de lista vazia falha", !get_max(lista, &x));
    check("remove_at de lista vazia falha", !remove_at(lista, 0, &x));
    check("remove_value de lista vazia falha", !remove_value(lista, 1));
    destroy_ordered_list(lista);
}

void test_clear() {
    t_ordered_list *lista = create_ordered_list(2);
    insert(lista, 1);
    insert(lista, 2);
    insert(lista, 3);
    clear(lista);
    check("clear esvazia", is_empty(lista));
    check("clear mantém o tamanho alocado", capacity(lista) == 4);
    check("insere de novo depois do clear", insert(lista, 7) && size(lista) == 1);
    destroy_ordered_list(lista);
}

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;

    test_create();
    test_insert();
    test_growth();
    test_search();
    test_remove();
    test_empty();
    test_clear();

    printf("\n%s (%d falhas)\n", falhas == 0 ? "todos os testes passaram" : "tem teste falhando", falhas);
    return falhas == 0 ? 0 : 1;
}
