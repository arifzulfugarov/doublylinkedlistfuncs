#include <stdlib.h>

typedef struct DNode {
  int value;
  struct DNode *prev;
  struct DNode *next;
} DNode;

typedef struct {
  DNode *head;
  DNode *tail;
} DList;

void dlist_init(DList *list) {

  list->head = NULL;
  list->tail = NULL;
  
}

void dlist_push_back(DList *list, int value) {


  DNode *node = (DNode *)malloc(sizeof(*node));
  if (node == NULL) {return;}

  node -> value = value;
  node->next = NULL;
  node->prev = list->tail;

  if (list->tail != NULL) {

      list->tail->next = node;
  } else {

    list->head = node;
  }
  

  list->tail = node;
  
}

int dlist_remove_first(DList *list, int value) {

  if (!list) {return -1;}

  DNode *current = list->head;
  while (current != NULL) {

      if (current->value == value) {

          if (current->prev != NULL) {
            current->prev->next = current -> next;
          }else {
              list->head = current->next;
          }

        if (current->next != NULL) {

            current->next->prev = current->prev;
        } else{
            list->tail = current->prev;
        }

        free(current);
        return 1;
      }

    current = current->next;
  }

  
  return 0;
}

void dlist_free(DList *list) {

  if (!list) {return;}

  DNode *node = list->head;
  while (node != NULL) {

      DNode *next = node->next;
      free(node);
      node = next;
  }

  list->head = NULL;
  list->tail = NULL;
  
  
}
