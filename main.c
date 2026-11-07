// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include"ordered_list.h"

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;

    t_ordered_list *lista = create_ordered_list(4);
    printf("size %d, capacity %d, vazia %d\n", size(lista), capacity(lista), is_empty(lista));
    destroy_ordered_list(lista);
    return 0;
}
