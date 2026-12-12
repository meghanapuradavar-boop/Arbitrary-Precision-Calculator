#include "apc.h"

/* Perform addition of two numbers */
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int carry = 0;
    int sum;

    while (temp1 != NULL || temp2 != NULL)
    {
        sum = carry;

        if (temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;
        sum = sum % 10;

        insert_at_first(headR, tailR, sum);
    }

    if (carry != 0)
    {
        insert_at_first(headR, tailR, carry);
    }

    return SUCCESS;
}