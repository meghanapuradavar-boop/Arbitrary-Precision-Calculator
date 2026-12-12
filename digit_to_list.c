#include "apc.h"

/* Store digits of both operands into doubly linked lists */
void digit_to_list(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   char *argv[])
{
    int i;
    Dlist *new;

    /* Store first operand */
    for (i = 0; argv[1][i] != '\0'; i++)
    {
        new = malloc(sizeof(Dlist));

        if (new == NULL)
            return;

        new->data = argv[1][i] - '0';
        new->prev = NULL;
        new->next = NULL;

        if (*head1 == NULL)
        {
            *head1 = new;
            *tail1 = new;
        }
        else
        {
            new->prev = *tail1;
            (*tail1)->next = new;
            *tail1 = new;
        }
    }

    /* Store second operand */
    for (i = 0; argv[3][i] != '\0'; i++)
    {
        new = malloc(sizeof(Dlist));

        if (new == NULL)
            return;

        new->data = argv[3][i] - '0';
        new->prev = NULL;
        new->next = NULL;

        if (*head2 == NULL)
        {
            *head2 = new;
            *tail2 = new;
        }
        else
        {
            new->prev = *tail2;
            (*tail2)->next = new;
            *tail2 = new;
        }
    }
}