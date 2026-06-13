#ifndef HEADER_H   // Prevent multiple inclusion of header file
#define HEADER_H

#include <stdio.h>   // Standard input/output functions
#include <stdlib.h>  // Memory allocation functions
#include <ctype.h>   // Character handling functions
#include <string.h>  // String handling functions

#define SUCCESS 0    // Macro for success return value
#define FAILURE -1   // Macro for failure return value

// Doubly Linked List node structure
typedef struct node
{
    int data;           // Stores single digit of number
    struct node *prev;  // Pointer to previous node
    struct node *next;  // Pointer to next node
} Dlist;

// FUNCTION DECLARATIONS

int add(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail);  // Adds two big numbers
int sub(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail);  // Subtracts two big numbers
int mul(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail);  // Multiplies two big numbers
int divi(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail); // Divides two big numbers

int validate_cla(int argc,char *argv[],char **num1,char **num2,char *op); // Validates command line arguments
void print_list(Dlist *head);   // Prints the number stored in list

int insert_last(Dlist **head, Dlist **tail, int data);   // Inserts node at end
int insert_first(Dlist **head, Dlist **tail, int data);  // Inserts node at beginning

void convert_to_list(char *str, Dlist **head, Dlist **tail); // Converts string to linked list

int compare(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2); // Compares two numbers

#endif   // End of header file