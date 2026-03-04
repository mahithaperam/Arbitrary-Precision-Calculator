#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;     // taking two temporary pointers to traverse through the lists.
    node *temp2 = tail2;
    int num1,num2,sum=0,carry=0,result=0;
    /* 1 8 0
      +__3_5_
      _2_1_5_ */
    while(temp1 || temp2)    // traverse till both the pointers reaches null.
    {
        if(temp1 != NULL)    // if the pointer is not equal to null
        {                           // since we will be adding starting from the tail digits so we are taking data form the tail i,e., temp1 is nothing but the tail1.
            num1 = temp1 -> data;   // from the above ex num1 = 0. 2nd iter => num1 = 8. 3rd iter => num1 = 1
            temp1 = temp1->prev;    /* shifting the pointer to the previous value of the list since,normally while adding we shift from right(tail) to left(head).
                                       Then while taking the data will get that previous digit(in the above ex. num1 = 8). In the 3rd iter the temp1 will become NULL*/
        }
        else            // if this list (list1) is empty but list 2 is non empty then only the while loop will execute.
        {
            num1 = 0;   // put the value as 0 so that it won't distrub the addition.
        }
        if(temp2 != NULL)
        {
            num2 = temp2 -> data;    // from the above ex. num2 = 5. 2nd iter => num2 = 3
            temp2 = temp2->prev;
        }
        else            // if this list (list2) is empty but list 1 is non empty then only the while loop will execute.
        {
            num2 = 0;     // when we reach the third digit(3rd iter) of num2 will put 0 because the 1 of 180(num1) must be added.
        }
        sum = num1 + carry + num2;   // 1st iteration => sum = 0+0+5 = 5. 2nd iter => sum = 8+0+3. 3rd iter => sum = 1+1+0
        result = sum%10;       // 1st iter => 5%10 = 5. 2nd iter => 11%10 = 1. 3rd iter => 2%10 = 2
        carry = sum/10;        // 1st iter => 5/10 = 0. 2nd iter => 11/10 = 1. 3th iter => 2/10 = 0
        insert_first(headR, tailR, result);    // 5 => 1 5 => 2 1 5
    }
    if(carry)
    {
        insert_first(headR,tailR,carry);     // if any carry is left after both the pointers have reached NULL. That carry will be directly inserted at the left near to the head.
    }                                        /* ex., 1 8 0
                                                   +_9_8_0_
                                                   _11_6_0*/
}
