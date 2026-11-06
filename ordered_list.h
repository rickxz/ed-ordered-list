// Herick Victor Rodrigues | SC3038904
#ifndef ORDERED_LIST_H
#define ORDERED_LIST_H

typedef struct {
    int max;
    int n;
    int *items;
} t_ordered_list;

t_ordered_list* create_ordered_list(int);
void destroy_ordered_list(t_ordered_list*);
void clear(t_ordered_list*);
int size(t_ordered_list*);
int capacity(t_ordered_list*);
int is_empty(t_ordered_list*);
int is_full(t_ordered_list*);
int insert(t_ordered_list*, int);
int search(t_ordered_list*, int, int*);
int get(t_ordered_list*, int, int*);
int get_min(t_ordered_list*, int*);
int get_max(t_ordered_list*, int*);
int remove_at(t_ordered_list*, int, int*);
int remove_value(t_ordered_list*, int);
void print_list(t_ordered_list*);

#endif
