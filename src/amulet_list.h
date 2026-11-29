#ifndef AMULET_LIST_H
#define AMULET_LIST_H

#include "amulet.h"

typedef struct AmuletNode{
    struct AmuletNode *next;
    Amulet amulet;
} AmuletNode;

typedef struct{
    AmuletNode *head;
    int count;
} AmuletList;

void amulet_list_clear(AmuletList *list);

bool amulet_list_add_start_amulet(AmuletList *list, Amulet amulet);
Amulet* amulet_list_find_amulet_with_index(AmuletList *list, int index);
bool amulet_list_remove_node_with_index(AmuletList *list, int index);

#endif