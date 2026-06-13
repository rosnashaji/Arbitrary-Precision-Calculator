/*
Name : Rosna Shaji
Date : 10-05-2026
Description : DS Project 1:- APC (Arbitrary Precision Calculator)

            Functionalities:-

            1. Input Validation:- Validates command line arguments for correct format and operator.Ensures numbers are valid and removes leading zeros.
            2. Conversion:- Converts input strings into Doubly Linked List representation.Each digit is stored in a node for large number handling.
            3. Addition:- Performs digit-wise addition from right to left.Handles carry and stores result in a new list.
            4. Subtraction:- Compares numbers and subtracts smaller from larger.Handles borrow and removes leading zeros.
            5. Multiplication:- Multiplies digits using manual method approach.Handles carry and accumulates partial results.
            6. Division:- Uses repeated subtraction to find quotient.Calculates remainder and prints decimal values.
            7. Comparison:- Compares two linked list numbers digit by digit.Determines greater, smaller, or equal values.
            8. Display:- Prints the result stored in linked list format.Traverses from head to tail to show number.
            9. Sign Handling:- Handles positive and negative numbers correctly.Determines final sign based on operation rules.
*/


#include "header.h"  // Include header file

int validate_cla(int argc,char *argv[],char **num1_str,char **num2_str,char *op)
{
    if(argc!=4)   // Check argument count
    {
        printf("Error: Invalid number of arguments\n");
        printf("Usage: ./a.out <num1> <operator> <num2>\n");
        return -1;
    }
    
    // Validate number 1
    int i = 0;
    if (argv[1][0] == '+' || argv[1][0] == '-')   // Skip sign
        i++;

    if (argv[1][i] == '\0')    // Check empty input
    {
        printf("Error: Invalid number\n");
        return FAILURE;
    }

    for (; argv[1][i] != '\0'; i++)
    {
        if (!isdigit(argv[1][i]))
        {
            printf("Error: Invalid number\n");
            return FAILURE;
        }
    }

    // Validate number 2
    i = 0;
    if (argv[3][0] == '+' || argv[3][0] == '-')   // Skip sign
        i++;

    if (argv[3][i] == '\0')
    {
        printf("Error: Invalid number\n");
        return FAILURE;
    }

    for (; argv[3][i] != '\0'; i++)
    {
        if (!isdigit(argv[3][i]))
        {
            printf("Error: Invalid number\n");
            return FAILURE;
        }
    }

    // Validate operator
    if (argv[2][1] != '\0' ||(argv[2][0] != '+' && argv[2][0] != '-' &&argv[2][0] != '*' && argv[2][0] != '/'))
    {
        printf("Error: Invalid operator\n");
        return FAILURE;
    }

    // Remove leading zeros (num1)
    i = 0;
    int sign1 = (argv[1][0] == '+' || argv[1][0] == '-');
    if (sign1)
        i = 1;

    while (argv[1][i] == '0' && argv[1][i + 1] != '\0')
    {
        i++;
    }
    *num1_str = argv[1] + i - sign1;

    // Remove leading zeros (num2)
    i = 0;
    int sign2 = (argv[3][0] == '+' || argv[3][0] == '-');
    if (sign2)
        i = 1;

    while (argv[3][i] == '0' && argv[3][i + 1] != '\0')
    {
        i++;
    }
    *num2_str = argv[3] + i - sign2;

    *op = argv[2][0];   // Store operator
    return SUCCESS;

}

void convert_to_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    // Skip sign (handle separately if needed)
    if (str[0] == '+' || str[0] == '-')      // Skip sign
        i = 1;

    for (; str[i] != '\0'; i++)
    {
        int digit = str[i] - '0';        // Insert digit
        insert_last(head, tail, digit);
    }
}

int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));      // Allocate node
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    // Empty list
    if (*head == NULL)
    {
        *head = *tail = new;   
        return SUCCESS;
    }

    // Insert at end
    (*tail)->next = new;
    new->prev = *tail;
    *tail = new;
    
    return SUCCESS;
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    //Create new node
    Dlist *new=malloc(sizeof(Dlist));
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    
    //if list is empty
    if(*head==NULL)
    {
        *head=new;
        *tail=new;
    }
    else
    {
        new->next=*head;     // Insert at beginning
        (*head)->prev=new;
        *head=new;
    }
    return 0;
}


int compare(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2)
{
    (void)tail1;
    (void)tail2;
    int len1 = 0, len2 = 0;
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    // count length of number1
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }

    // count length of number2
    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    // compare lengths
    if (len1 > len2)
        return 1;
    else if (len1 < len2)
        return -1;

    
    temp1 = *head1;
    temp2 = *head2;

    while (temp1 && temp2)   // Compare digits
    {
        if (temp1->data > temp2->data)
            return 1;
        else if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0; // equal
}


void print_list(Dlist *head)
{
    if (head == NULL)
    {
        printf("INFO : List is empty\n");   // Empty list
    }
    else
    {
        while (head)
        {
            printf("%d", head->data);   // Print digit
            head = head->next;
        }
    }
}


int get_sign(char **str)
{
    int sign = 1;
    if(**str == '-')   // Negative
    {
        sign = -1;
        (*str)++;
    }
    else if(**str == '+')   // Positive
    {
        (*str)++;
    }
    return sign;
}

int main(int argc,char *argv[])
{
    char operator;
    Dlist *head1=NULL;
    Dlist *tail1=NULL;
    Dlist *head2=NULL;
    Dlist *tail2=NULL;
    Dlist *res_head=NULL;
    Dlist *res_tail=NULL;
    char *num1_str;
    char *num2_str;

    if (validate_cla(argc, argv, &num1_str, &num2_str, &operator) != SUCCESS)
    {
        return -1;
    }
    int sign1 = get_sign(&num1_str);    // Get sign
    int sign2 = get_sign(&num2_str);

    // Step 3: Convert string → DLL
    convert_to_list(num1_str, &head1, &tail1);   // Convert numbers
    convert_to_list(num2_str, &head2, &tail2);


    //Step 4: Perform operation
    switch (operator)
    {
        case '+':      // Addition
        {
            int is_negative = 0;

            if (sign1 == sign2)
            {
                add(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
                is_negative = (sign1 == -1);
            }
            else
            {
                int cmp = compare(&head1, &tail1, &head2, &tail2);

                if (cmp == 0)
                {
                    insert_first(&res_head, &res_tail, 0);
                }
                else if (cmp > 0)
                {
                    // number1 > number2
                    sub(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
                    is_negative = (sign1 == -1);
                }
                else
                {
                    // number2 > number1
                    sub(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);
                    is_negative = (sign2 == -1);
                }
            }

            printf("Addition done Successfully\n");\
            if (is_negative)
                printf("-");

            // Print result
            print_list(res_head);
            printf("\n");
            break;
        }

        case '-':     // Subtraction
        {
            int is_negative = 0;

            if (sign1 != sign2)
            {
                add(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);
                is_negative = (sign1 == -1);
            }
            else
            {
                int cmp = compare(&head1, &tail1, &head2, &tail2);

                if (cmp == 0)
                {
                    insert_first(&res_head, &res_tail, 0);
                }
                else if (cmp > 0)
                {
                    // num1 > num2
                    sub(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);

                    if (sign1 == -1)
                        is_negative = 1;  // (-a) - (-b) when a > b → negative
                }
                else
                {
                    // num2 > num1
                    sub(&head2, &tail2, &head1, &tail1, &res_head, &res_tail);

                    if (sign1 == 1)
                        is_negative = 1;  // a - b where b > a → negative
                }
            }
            printf("Subtraction done Successfully\n");
            if (is_negative)
                printf("-");

            // Print result
            print_list(res_head);
            printf("\n");

            break;
        }

        case '*':    // Multiplication
        {
            int is_negative = 0;

            mul(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);

            if (sign1 * sign2 == -1)
                is_negative = 1;

            printf("Multiplication done Successfully\n");
            
            if (is_negative)
                printf("-");

            print_list(res_head);
            printf("\n");
            break;
        }

        case '/':       // Division
        {
            int is_negative = 0;

            // check divide by zero
            if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
            {
                printf("Error: Division by zero\n");
                break;
            }

            printf("Division done successfully\n");

            divi(&head1, &tail1, &head2, &tail2, &res_head, &res_tail);

        
            if (sign1 * sign2 == -1)
                is_negative = 1;

            

            if (is_negative)
                printf("-");

            break;
        }
         
        default:    printf("Invalid operator\n");
                    return 0;
    }

    return SUCCESS;
}