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
    destroy_ordered_list(lista);
    return 0;
}
