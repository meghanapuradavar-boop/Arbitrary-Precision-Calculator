#include "apc.h"

int compare_numbers(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *temp1 = head1, *temp2 = head2;

    while (temp1 != NULL) { len1++; temp1 = temp1->next; }
    while (temp2 != NULL) { len2++; temp2 = temp2->next; }

    if (len1 > len2) return 1;
    if (len1 < len2) return -1;

    temp1 = head1;
    temp2 = head2;

    while (temp1 != NULL)
    {
        if (temp1->data > temp2->data) return 1;
        if (temp1->data < temp2->data) return -1;
        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

void remove_leading_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

void subtract_numbers(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = tail1, *temp2 = tail2;
    int borrow = 0;

    while (temp1 != NULL)
    {
        int num1 = temp1->data;
        int num2 = 0;

        if (temp2 != NULL)
        {
            num2 = temp2->data;
            temp2 = temp2->prev;
        }

        num1 = num1 - borrow;

        if (num1 < num2)
        {
            num1 = num1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_at_first(headR, tailR, num1 - num2);
        temp1 = temp1->prev;
    }

    remove_leading_zeros(headR, tailR);
}

int subtraction(Dlist **head1, Dlist **tail1, 
                Dlist **head2, Dlist **tail2, 
                Dlist **headR, Dlist **tailR,
                int *is_negative)
{
    *is_negative = 0;
    int comparison = compare_numbers(*head1, *head2);

    if (comparison == 0)
    {
        insert_at_first(headR, tailR, 0);
        return SUCCESS;
    }

    if (comparison > 0)
    {
        subtract_numbers(*tail1, *tail2, headR, tailR);
        return SUCCESS;
    }

    /* Second number is larger -> output will be negative */
    subtract_numbers(*tail2, *tail1, headR, tailR);
    *is_negative = 1;

    return SUCCESS;
}