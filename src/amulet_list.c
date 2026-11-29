#include "amulet_list.h"
#include <stdlib.h> //malloc

void amulet_list_clear(AmuletList *list){
    if (list == NULL){
        return;
    }

    AmuletNode *node = list->head;

    while(node != NULL){
        AmuletNode *next = node->next;
        free(node);
        node = next;
    }

    list->head = NULL;
    list->count = 0;
}

bool amulet_list_add_start_amulet(AmuletList *list, Amulet amulet){
    if (list == NULL){
        return false;
    }

    AmuletNode *newNode = malloc(sizeof *newNode);
    if (newNode == NULL){
        return false;
    }

    newNode->amulet = amulet;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
    return true;
}


Amulet* amulet_list_find_amulet_with_index(AmuletList *list, int index){
    if (list == NULL){
        return NULL;
    }

    if (index < 0 || index >= list->count){
        return NULL;
    }

    AmuletNode *node = list->head;
    for (int i = 0; i < index; i++){
        node = node->next;
    }

    return &node->amulet;
}


bool amulet_list_remove_node_with_index(AmuletList *list, int index){
    if (list == NULL){
        return false;
    }

    if (index < 0 || index >= list->count){
        return false;
    }

    AmuletNode *removed;

    if (index == 0){
        removed = list->head;
        list->head = removed->next;
    }
    else{
        AmuletNode *previous = list->head;

        for (int i = 0; i < index - 1; i++){
            previous = previous->next;
        }

        removed = previous->next;
        previous->next = removed->next;
    }

    free(removed);
    list->count--;

    return true;
}