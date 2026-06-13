#include "header.h"   // Include header file

int add(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail)
{
    (void)head1;
    (void)head2;
    *res_head = NULL;     // Initialize result list
    *res_tail = NULL;
    int carry=0;          // Carry for addition
    Dlist *t1 = *tail1;   // Pointer to last digit of num1
    Dlist *t2 = *tail2;   // Pointer to last digit of num2

    while(t1!=NULL || t2!=NULL || carry!=0)    // Loop until all digits processed
    {
        int sum=carry;     // Start with carry
        if(t1!=NULL)
        {
            sum=sum + t1->data;    // Add digit from num1
            t1=t1->prev;
        }
        if(t2!=NULL)
        {
            sum=sum+t2->data;    // Add digit from num2
            t2=t2->prev;
        }
        carry = sum/10;    // Update carry
        insert_first(res_head, res_tail, sum%10);   // Insert result digit
    } 
    return 0;  
}

int sub(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail)
{
    *res_head = NULL;   // Initialize result list
    *res_tail = NULL;

    int len1 = 0, len2 = 0;
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    // find lengths
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }

    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    int sign = 0;  // Flag for swapping

    // decide bigger number
    if (len1 < len2)
        sign = 1;
    else if (len1 == len2)
    {
        temp1 = *head1;
        temp2 = *head2;

        while (temp1 && temp2)  //compare digits
        {
            if (temp1->data < temp2->data)
            {
                sign = 1;
                break;
            }
            else if (temp1->data > temp2->data)
                break;

            temp1 = temp1->next;
            temp2 = temp2->next;
        }
    }

    // swap if needed
    if (sign)
    {
        Dlist *t;

        t = *head1; *head1 = *head2; *head2 = t;
        t = *tail1; *tail1 = *tail2; *tail2 = t;
    }

    Dlist *p1 = *tail1;
    Dlist *p2 = *tail2;

    int borrow = 0;

    // subtraction loop
    while (p1 != NULL || p2 != NULL)
    {
        int x = (p1) ? p1->data : 0;  // Digit from num1
        int y = (p2) ? p2->data : 0;  // Digit from num2

        int diff = x - y - borrow;

        if (diff < 0)   // Handle borrow
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(res_head, res_tail, diff);  // Store result digit

        if (p1) p1 = p1->prev;
        if (p2) p2 = p2->prev;
    }

    // remove leading zeros
    while (*res_head && (*res_head)->data == 0 && (*res_head)->next)
    {
        Dlist *temp = *res_head;
        *res_head = (*res_head)->next;
        (*res_head)->prev = NULL;
        free(temp);
    }

    if (sign)           // Print negative sign if swapped
        printf("-");

    return 0;
}

int mul(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **res_head, Dlist **res_tail)
{
    Dlist *l2_temp, *l1_temp;
    Dlist *temp_h = NULL, *temp_t = NULL;  // Temporary result
    Dlist *final_h = NULL, *final_t = NULL;   // Final result
    Dlist *sum_h, *sum_t;

    int pos = 0;  // Position shift
    int digit2, res_mul, carry;
    int i;

    *res_head = *res_tail = NULL;
    if ((*head1)->data == 0 && (*head1)->next == NULL)  // If num1 is 0
    {
        insert_last(res_head, res_tail, 0);
        return 0;
    }
    if ((*head2)->data == 0 && (*head2)->next == NULL)  // If num2 is 0
    {
        insert_last(res_head, res_tail, 0);
        return 0;
    }

    for (l2_temp = *tail2; l2_temp != NULL; l2_temp = l2_temp->prev)  // Loop num2
    {
        digit2 = l2_temp->data;
        temp_h = temp_t = NULL;
        carry = 0;

        for (l1_temp = *tail1; l1_temp != NULL; l1_temp = l1_temp->prev)  // Multiply digits
        {
            res_mul = (l1_temp->data * digit2) + carry;

            carry = res_mul / 10;

            insert_first(&temp_h, &temp_t, res_mul % 10);
        }

        if (carry > 0)  // Add remaining carry
        {
            insert_first(&temp_h, &temp_t, carry);
        }

        for (i = 0; i < pos; i++)  //shift left
        {
            insert_last(&temp_h, &temp_t, 0);
        }

        // Add to final result 
        if (final_h == NULL)
        {
            final_h = temp_h;
            final_t = temp_t;
        }
        else
        {
            sum_h = sum_t = NULL;
            add(&temp_h, &temp_t,&final_h, &final_t,&sum_h, &sum_t);
            final_h = sum_h;
            final_t = sum_t;
        }

        pos++;  // Increase shift
    }

    *res_head = final_h;  // Store final result
    *res_tail = final_t;

    return 0;
}

int divi(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail)
{
    // Division by zero
    if (*head2 == NULL || ((*head2)->data == 0 && (*head2)->next == NULL))
    {
        printf("Error: Division by zero\n");
        return -1;
    }

    if (compare(head1, tail1, head2, tail2) == -1)   // If dividend < divisor
    { 
        insert_last(res_head, res_tail, 0);
    }
    else
    {
        Dlist *count_head = NULL, *count_tail = NULL;  // Accumulator
        Dlist *one_head = NULL, *one_tail = NULL;  // Value 1

        insert_last(&one_head, &one_tail, 1);
        insert_last(&count_head, &count_tail, 0);

        *res_head = NULL;
        *res_tail = NULL;

        while (1)
        {
            Dlist *temp1_head = NULL, *temp1_tail = NULL;

            add(&count_head, &count_tail, head2, tail2,&temp1_head, &temp1_tail); // Add divisor

            int cmp = compare(&temp1_head, &temp1_tail, head1, tail1);

            if (cmp == 1) // Stop if exceeded
                break;

            count_head = temp1_head;
            count_tail = temp1_tail;

            // increment result
            Dlist *r_head = NULL, *r_tail = NULL;

            if (*res_head == NULL)
            {
                insert_last(&r_head, &r_tail, 1);  // First quotient digit
            }
            else
            {
                add(res_head, res_tail, &one_head, &one_tail,&r_head, &r_tail);  // Increment quotient
            }

            *res_head = r_head;
            *res_tail = r_tail;

            if (cmp == 0)  // Exact division
                break;
        }

        if (*res_head == NULL)
        {
            insert_last(res_head, res_tail, 0);
        }
    }

    print_list(*res_head);  // Print integer part

   
    Dlist *prod_h = NULL, *prod_t = NULL;
    Dlist *rem_h = NULL, *rem_t = NULL;


    mul(res_head, res_tail, head2, tail2, &prod_h, &prod_t);  // quotient * divisor
    sub(head1, tail1, &prod_h, &prod_t, &rem_h, &rem_t);   // remainder

    if (rem_h->data == 0 && rem_h->next == NULL)  // No remainder
    {
        printf("\n");
        return 0;
    }

   
    printf(".");  // Print decimal point

    for (int i = 0; i < 3; i++)  // Generate decimal digits
    {
        // remainder = remainder * 10
        insert_last(&rem_h, &rem_t, 0);  // remainder * 10

        int digit = 0;

        while (compare(&rem_h, &rem_t, head2, tail2) >= 0)
        {
            Dlist *temp_h = NULL, *temp_t = NULL;

            sub(&rem_h, &rem_t, head2, tail2, &temp_h, &temp_t);  // Subtract divisor

            rem_h = temp_h;
            rem_t = temp_t;
            digit++;
        }

        printf("%d", digit);  // Print decimal digit

        // stop if remainder becomes 0
        if (rem_h->data == 0 && rem_h->next == NULL)
            break;
    }

    printf("\n");

    return 0;
}
