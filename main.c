// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include"ordered_list.h"

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;

    t_ordered_list *lista = create_ordered_list(2);
    int valores[] = {50, 10, 40, 20, 30};
    for (int i = 0; i < 5; i++) {
        insert(lista, valores[i]);
    }
    print_list(lista);
    printf("size %d, capacity %d\n", size(lista), capacity(lista));

    int index;
    if (search(lista, 40, &index)) {
        printf("40 está no índice %d\n", index);
    }
    remove_value(lista, 10);
    int x;
    remove_at(lista, 0, &x);
    printf("removido do começo: %d\n", x);
    get_min(lista, &x);
    printf("menor: %d\n", x);
    get_max(lista, &x);
    printf("maior: %d\n", x);
    print_list(lista);
    destroy_ordered_list(lista);
    return 0;
}
