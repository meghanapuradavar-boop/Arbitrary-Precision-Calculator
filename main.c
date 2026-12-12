
/* 
Name : Meghana Puradavar
Username : 26010_025
Date : 01-09-2026
batch : 26010A

Arbitrary Precision Calculator — Project Documentation

1. Project Title

Arbitrary Precision Calculator (APC) Using Doubly Linked List in C

2. Introduction

An Arbitrary Precision Calculator (APC) is a calculator designed to perform arithmetic operations on very large integers that cannot be stored using normal C data types such as int, long, or long long.

In this project, every digit of the input number is stored in a doubly linked list. Arithmetic operations are then performed digit-by-digit, similar to manual arithmetic.

The project supports:

Addition +
Subtraction -
Multiplication *
Division /

This type of project is commonly used to demonstrate data structures, dynamic memory allocation, pointers, and algorithm design.

3. Problem Statement

Normal C data types have a fixed storage capacity.

For example:

int
long
long long

can only store numbers within their respective ranges.

If we try to calculate:

123456789123456789123456789
+
987654321987654321987654321

a normal integer data type cannot store these numbers safely.

Therefore, the objective of this project is to develop a calculator that can process very large integers using a dynamic data structure instead of relying on fixed-size integer variables.

4. Objectives

-> The main objectives are:

To understand doubly linked lists.
To store very large numbers dynamically.
To implement arithmetic operations manually.
To understand pointer manipulation.
To use dynamic memory allocation.
To implement carry and borrow operations.
To develop a modular C program.
To handle errors such as division by zero.
To understand command-line arguments.
To improve problem-solving and algorithmic skills. */

#include "apc.h"

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;
    int is_negative = 0;

    if (argc != 4)
    {
        printf("Usage: ./apc operand1 operator operand2\n");
        return FAILURE;
    }

    char operator = argv[2][0];

    switch (operator)
    {
        case '+':
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);
            addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        case '-':
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);
            subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, &is_negative);
            break;

        case '*':
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);
            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        case '/':
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);
            if (division(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
            {
               return FAILURE;
            }
            break;

        default:
            printf("Invalid operator\n");
            return FAILURE;
    }

    printf("Result = ");
    if (is_negative)
    {
        printf("-");
    }
    print_list(headR);

    return SUCCESS;
}