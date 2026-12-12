#include "apc.h"

/* Delete complete list */
void delete_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while (temp != NULL)
    {
        Dlist *del = temp;
        temp = temp->next;
        free(del);
    }

    *head = NULL;
    *tail = NULL;
}


/* Remove leading zeros */
void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;

        free(temp);
    }
}


/* Compare two numbers */
int compare(Dlist *head1, Dlist *head2)
{
    int len1 = 0;
    int len2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while (temp1 != NULL)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}


/* Subtract divisor from remainder */
void subtract_lists(Dlist **head1, Dlist **tail1,
                    Dlist *head2, Dlist *tail2)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = tail2;

    int borrow = 0;

    while (temp1 != NULL)
    {
        int a = temp1->data - borrow;
        int b = 0;

        if (temp2 != NULL)
        {
            b = temp2->data;
            temp2 = temp2->prev;
        }

        if (a < b)
        {
            a = a + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        temp1->data = a - b;

        temp1 = temp1->prev;
    }

    remove_zeros(head1, tail1);
}


/* Division */
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *remainder = NULL;
    Dlist *remTail = NULL;

    Dlist *temp;

    int qdigit;

    /* Division by zero */
    if (*head2 == NULL ||
        ((*head2)->data == 0 &&
         (*head2)->next == NULL))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    /*
     * If dividend < divisor,
     * quotient is zero.
     */
    if (compare(*head1, *head2) < 0)
    {
        insert_at_first(headR, tailR, 0);
        return SUCCESS;
    }

    /*
     * Process dividend from left to right.
     */
    temp = *head1;

    while (temp != NULL)
    {
        /*
         * Append one digit to remainder.
         */
        Dlist *new = malloc(sizeof(Dlist));

        if (new == NULL)
            return FAILURE;

        new->data = temp->data;
        new->next = NULL;
        new->prev = remTail;

        if (remainder == NULL)
        {
            remainder = new;
            remTail = new;
        }
        else
        {
            remTail->next = new;
            remTail = new;
        }

        remove_zeros(&remainder, &remTail);

        /*
         * Find quotient digit.
         */
        qdigit = 0;

        while (compare(remainder, *head2) >= 0)
        {
            subtract_lists(&remainder, &remTail,
                           *head2, *tail2);

            qdigit++;
        }

        /*
         * Store quotient digit.
         *
         * Since we process from left to right,
         * insert_at_first() would reverse the answer.
         * Therefore we append the digit.
         */
        Dlist *qnew = malloc(sizeof(Dlist));

        if (qnew == NULL)
            return FAILURE;

        qnew->data = qdigit;
        qnew->next = NULL;
        qnew->prev = *tailR;

        if (*headR == NULL)
        {
            *headR = qnew;
            *tailR = qnew;
        }
        else
        {
            (*tailR)->next = qnew;
            *tailR = qnew;
        }

        temp = temp->next;
    }

    remove_zeros(headR, tailR);

    delete_list(&remainder, &remTail);

    return SUCCESS;
}