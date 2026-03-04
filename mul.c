#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR1, node **tailR1)
{
    node *temp1=tail1,*temp2=tail2,*headR2=NULL,*tailR2=NULL,*headAR=NULL,*tailAR=NULL;
    int count=0,carry,num1,num2,mul,res;

    /* 1 2 3   -> num1
    _x_2_3_4_  -> num2
       4 9 2
     3 6 9 0
  _2_4_6_0_0_
  _2_8_7_8_2_*/
    while(temp2)   // will iterate till all the num1 digits are multiplied with num2 digits. So, generally when we multiply we multiply staring from right most digit of num2 to all the digits of num1. and same repeats.
    {
        carry=0;
        for (int i = 0; i < count; i++)    // 2nd iteration => count=1 || count=2
            insert_first(&headR2, &tailR2, 0);  // the zero below 2 of 492 will be added. Now, two zeros will be added(the zeros below 3690).
        while(temp1)    // inner loop will help num2 to go to every digit of num1.
        {
            num1=temp1->data;     // 3 of num1 will be stored in num1. num1=2. num1 = 1. (same for all the next iterations of num2)
            num2=temp2->data;     // 4 of num2 will be stored in num2. num2=4. num2 = 4. || 2=> iteration of temp2, num2=3. num2=3. num2=3. || 3rd=> num2=2. num2=2. num2=2.
            mul=num1*num2+carry;  // mul = 3*4 = 12. mul = 2*4+1 = 9. mul = 1*4+0 = 4 || mul = 3*3+0 = 9. mul = 2*3+0 = 6. mul = 1*3+0 = 3. || mul = 3*2+0=6. mul = 2*2+0 = 4. mul = 1*2+0 = 2.
            res=mul%10;           // res = 12%10 = 2. res = 9%10 = 9. res = 4%10 = 4  || res = 9%10 = 9. res = 6%10 = 6. res = 3%10 = 3. || res = 6%10 = 6. res = 4%10 = 4. res = 2%10 = 2.
            carry=mul/10;         // carry = 12/10 = 1. carry = 9/10 = 0. carry = 4/10 = 0 || carry = 9/10 = 0. carry = 6/10 = 0. carry = 3/10 = 0. || carry = 6/10 = 0. carry = 4/10 = 0. carry = 2/10 = 0.
            if(count == 0)
                insert_first(headR1,tailR1,res);    // 1st iteration => 2 will go into result list-1. 9 will go. 4 will go.
            else
                insert_first(&headR2,&tailR2,res);   // 2nd iteration => 9 will go to result list-2. 6 will go. 3 will go. || 3rd=> 6 will go. 4 will go. 2 will go.
            temp1=temp1->prev;    // pointer goes to prev digit of num1(traverse).
        }
        if(carry)     // 1st time=> carry=0. || 2nd time=> carry=0. || 3rd time=> carry=0.
        {
            if(count == 0)
                insert_first(headR1,tailR1,carry);
            else
                insert_first(&headR2,&tailR2,carry);
        }
        if(count)    // 1st time -> count = 0. || 2nd time onwards will enter into this if statement. || 3rd time entered.
        {
            addition(*tailR1,tailR2,&headAR,&tailAR);     // the sum of 492 which is present in R1 and 3690 present in R2 will be added and get stored in AR(addition result) temp. list. || 4182+24600 = 28782.
            delete_list(headR1,tailR1);      // R1 is deleted so that it can be used again.
            delete_list(&headR2,&tailR2);    // R2 is also for the same reason.
            *headR1 = headAR;        // now the R1 will get stored with sum of 492 and 3690 = 4182. || 28782 will be stored.
            *tailR1 = tailAR;
            headAR = tailAR = NULL;     // now AR will be empty to help storing other sums.
        }
        temp2=temp2->prev;   // pointer goes to prev digit of num2(traverse).
        temp1=tail1;      // for num1 coming back to the first digit.
        count++;    // count = 1.
    }
}

/* R1 list will store first multiply number (492) after adding it to 2nd(3690) it will always store the sum of the numbers.
   R2 list will store the multiply numbers as and when they come
   AR list is used to store the sum and transfer it to the Ri*/
