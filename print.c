#include "apc.h"

/* Display all elements of the result linked list */
void print_list(Dlist *head)
{
    Dlist *temp = head;

    while (temp != NULL)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }

    printf("\n");
}