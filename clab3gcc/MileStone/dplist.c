#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "dplist.h"


struct dplist_node {
    dplist_node_t *prev, *next;
    void *element;
};

struct dplist {
    dplist_node_t *head;
    void *(*element_copy)(void *src_element);
    void (*element_free)(void **element);
    int (*element_compare)(void *x, void *y);
};

dplist_t *dpl_create(
        void *(*element_copy)(void *src_element),
        void (*element_free)(void **element),
        int (*element_compare)(void *x, void *y)
) {
    dplist_t *list;
    list = malloc(sizeof(struct dplist));
    list->head = NULL;
    list->element_copy = element_copy;
    list->element_free = element_free;
    list->element_compare = element_compare;
    return list;
}

void dpl_free(dplist_t **list, bool free_element) {
    if (list == NULL || *list == NULL) return;
    
    dplist_node_t *current = (*list)->head;
    while (current != NULL) {
        dplist_node_t *next = current->next;
        
       
            (*list)->element_free(&(current->element));
        
        
        free(current);
        current = next;
    }
    free(*list);
    *list = NULL;
}

dplist_t *dpl_insert_at_index(dplist_t *list, void *element, int index, bool insert_copy) {
    dplist_node_t *ref_at_index, *list_node;
    if (list == NULL) return NULL;

    list_node = malloc(sizeof(dplist_node_t));
    
    // Copy element based on insert_copy parameter
    if (insert_copy && list->element_copy != NULL) {
        list_node->element = list->element_copy(element);
    } else {
        list_node->element = element;
    }
    
    if (list->head == NULL) { // covers case 1
        list_node->prev = NULL;
        list_node->next = NULL;
        list->head = list_node;
    } else if (index <= 0) { // covers case 2
        list_node->prev = NULL;
        list_node->next = list->head;
        list->head->prev = list_node;
        list->head = list_node;
    } else {
        ref_at_index = dpl_get_reference_at_index(list, index);
        assert(ref_at_index != NULL);
        
        if (index < dpl_size(list)) { // covers case 4
            list_node->prev = ref_at_index->prev;
            list_node->next = ref_at_index;
            ref_at_index->prev->next = list_node;
            ref_at_index->prev = list_node;
        } else { // covers case 3
            assert(ref_at_index->next == NULL);
            list_node->next = NULL;
            list_node->prev = ref_at_index;
            ref_at_index->next = list_node;
        }
    }
    return list;
}

dplist_t *dpl_remove_at_index(dplist_t *list, int index, bool free_element) {
    if (list == NULL || list->head == NULL) return NULL;
    
    dplist_node_t *to_remove = dpl_get_reference_at_index(list, index);
    if (to_remove == NULL) return list;
    
    //Removing the head
    if (to_remove->prev == NULL) {
        list->head = to_remove->next;
        if (list->head != NULL) {
            list->head->prev = NULL;
        }
    }
    //Removing the tail
    else if (to_remove->next == NULL) {
        to_remove->prev->next = NULL;
    }
    //Removing from the middle
    else {
        to_remove->prev->next = to_remove->next;
        to_remove->next->prev = to_remove->prev;
    }
    
    if (free_element && list->element_free != NULL) {
        list->element_free(&(to_remove->element));
    }
    
    free(to_remove);
    return list;
}

int dpl_size(dplist_t *list) {
    if (list == NULL || list->head == NULL) return 0;
    
    int size = 0;
    dplist_node_t *current = list->head;
    while (current != NULL) {
        size++;
        current = current->next;
    }
    return size;
}

void *dpl_get_element_at_index(dplist_t *list, int index) {
    dplist_node_t *node = dpl_get_reference_at_index(list, index);
    if (node == NULL) {
        return NULL;
    }
    return node->element;
}

int dpl_get_index_of_element(dplist_t *list, void *element) {
    if (list == NULL || list->head == NULL) return -1;
    
    dplist_node_t *current = list->head;
    int index = 0;
    
    while (current != NULL) {
        if (list->element_compare(current->element, element) == 0) {
        return index;
        }
        current = current->next;
        index++;
    }
    return -1;
}

dplist_node_t *dpl_get_reference_at_index(dplist_t *list, int index) {
    if (list == NULL || list->head == NULL) return NULL;
    
    int list_size = dpl_size(list);
    dplist_node_t *current = list->head;
    
    // return head
    if (index <= 0) {
        return list->head;
    }
    
    //return last node
    if (index >= list_size - 1) {
        while (current->next != NULL) {
            current = current->next;
        }
        return current;
    }
    
    // Index in the middle
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}

void *dpl_get_element_at_reference(dplist_t *list, dplist_node_t *reference) {
    if (list == NULL || reference == NULL) return NULL;
    return reference->element;
}
