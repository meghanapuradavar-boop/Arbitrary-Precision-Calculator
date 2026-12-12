#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    int len1 = 0;
    int len2 = 0;
    int i, j;
    int product;
    int carry;

    Dlist *temp1;
    Dlist *temp2;

    /* Find length of first number */
    temp1 = *head1;

    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    /* Find length of second number */
    temp2 = *head2;

    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    /* Array to store multiplication result */
    int result[len1 + len2];

    /* Initialize result array */
    for (i = 0; i < len1 + len2; i++)
    {
        result[i] = 0;
    }

    /*
     * Multiply each digit of first number
     * with each digit of second number.
     */
    temp1 = *tail1;
    i = len1 - 1;

    while (temp1 != NULL)
    {
        temp2 = *tail2;
        j = len2 - 1;

        while (temp2 != NULL)
        {
            product = temp1->data * temp2->data;

            result[i + j + 1] =
                result[i + j + 1] + product;

            temp2 = temp2->prev;
            j--;
        }

        temp1 = temp1->prev;
        i--;
    }

    /*
     * Handle carry
     */
    for (i = len1 + len2 - 1; i > 0; i--)
    {
        carry = result[i] / 10;

        result[i] = result[i] % 10;

        result[i - 1] =
            result[i - 1] + carry;
    }

    /*
     * Remove leading zeros
     */
    i = 0;

    while (i < len1 + len2 - 1 && result[i] == 0)
    {
        i++;
    }

    /*
     * Store result in doubly linked list.
     *
     * We use insert_at_first(), so we insert
     * digits from right to left.
     */
    for (j = len1 + len2 - 1; j >= i; j--)
    {
        insert_at_first(headR, tailR, result[j]);
    }

    return SUCCESS;
}