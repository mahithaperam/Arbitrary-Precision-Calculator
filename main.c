/*NAME        : Mahitha Reddy Peram
  DATE        : 08/02/2026
  DESCRIPTION : This project implements an Arbitrary Precision Calculator using Doubly Linked Lists in C.
				It performs arithmetic operations like addition, subtraction, multiplication, and division on very large integers beyond normal data type limits.
				Each digit of the operand is stored as a node, enabling accurate computation digit-by-digit with proper carry and borrow handling.
				The program supports signed numbers, leading zero removal, and command-line based input validation for efficient execution..*/

#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
	int p_flag1 = 0,p_flag2 = 0,n_flag1 = 0,n_flag2=0,result_sign=0;

    // Validation
	if(cla_validation(argc, argv) == FAILURE)
	{
		return 0;
	}
    // Create 2 lists of operands
	create_list(argv[1],&head1,&tail1);    // calling the create list fn. for operand 1 (argv[1])
	create_list(argv[3],&head2,&tail2);    // calling the create list fn. for operand 2 (argv[3])

    // Remove pre zeros
	remove_pre_zeros(&head1);       // removing the pre zeros for operand 1 and 2(numbers entered by the user)
	remove_pre_zeros(&head2);

	if(argv[1][0] == '+')        // if the operand 1 is a +ve value then making the positive flag of operand1 1.
		p_flag1 = 1;
	else if(argv[1][0] == '-')    // else making -ve value 1.
		n_flag1 = 1;
	if(argv[3][0] == '+')       // if the operand 2 is a +ve value then making the positive flag of operand2 1.
		p_flag2 = 1;
	else if(argv[3][0] == '-')   // else making -ve value 1.
		n_flag2 = 1;

    char oper = argv[2][0];      // operator   CLA => ./a.out 2 + 3, the + will come.

	if(oper == '+')    // if the 3rd argument(index 2) in CLA (./a.out 2 + 3) is + then the following cases happen.
	{
		// -a + -b
		if(n_flag1 == 1 && n_flag2 == 1)     // if both the values are +ve then addition should take place. -10 + -20 = -30
		{
			oper = '+';
		}
		// +a + -b
		else if(n_flag1 == 0 && n_flag2 == 1)   // +10 + -20 = -10, sub takes place
		{
			oper = '-';
		}
		// -a + +b
		else if(n_flag1 == 1 && n_flag2 == 0)   // -10 + +20 = 10, sub takes place
		{
			oper = '-';
		}
	}
	else if(oper == '-')
	{
		// -a - -b
		if(n_flag1 == 1 && n_flag2 == 1)    // -10 + -20 = -30, sub takes place
		{
			oper = '-';
		}
		// +a - -b
		else if(n_flag1 == 0 && n_flag2 == 1)    // 10 - -20 = 30, add takes place
		{
			oper = '+';
		}
		// -a - +b
		else if(n_flag1 == 1 && n_flag2 == 0)    // -10 - +20 = -30, add takes place
		{
			oper = '+';
		}
	}

    switch(oper)
    {
	case '+':
		addition(tail1, tail2, &headR, &tailR);  // tail1 and tail2 are passed by value, and headR and tailR are passed by reference.
		if(n_flag1 == 1 && n_flag2 == 0)
			result_sign = 1;
		else
			result_sign = (n_flag1 && n_flag2);
	    break;

	case '-':
	{
		int ret = compare_list(head1,head2);       // compare_list fn. would have compared the num1 and num2.
		if(ret == OPERAND1)         // this becomes true if OPERAND1 is returned from compare_list function.Then the num1 is bigger so it passes first to the subtraction fn.
		{
			subtraction(tail1,tail2,&headR,&tailR);     // num1's tail first (tail1), then num2's tail (tail2) is passed
			result_sign = n_flag1;
		}
		else if(ret == OPERAND2)    // this becomes true if OPERAND2 is returned from compare_list function.Then the num2 is bigger so it passes first to the subtraction fn.
		{
			subtraction(tail2,tail1,&headR,&tailR);    // num2's tail first (tail1), then num1's tail (tail2) is passed
			result_sign = !n_flag1;
		}
		else if(ret == SAME)
		{
			insert_first(&headR,&tailR,0);
			result_sign = 0;
		}
	}
	    break;

	case 'x':
	case 'X':
	{
		multiplication(tail1, tail2, &headR, &tailR);   // calling the multiplication fn.
		result_sign = (n_flag1 != n_flag2);
	}
	    break;

	case '/':
	     if(head2->data==0)
		 {
			printf(YELLOW"Runtime error : Divide by zero\n"RESET);
			return 0;
		 }
		division(head1, head2, tail2,&headR,&tailR);   // calling the division fn.
		result_sign = (n_flag1 != n_flag2);
	    break;

	default:
	    printf("Invalid operator\n");
    }
	remove_pre_zeros(&headR);    // removing the pre zeros for the result. It must be done before printing.

	printf(YELLOW"=========================================================\n"RESET);
	printf(CYAN"                       APC CALCULATOR                    \n"RESET);
	printf(YELLOW"=========================================================\n"RESET);

	printf(MAGENTA"OPERAND1 -> " RESET WHITE "%s\n" RESET,argv[1]);
	printf(MAGENTA"OPERATOR -> " RESET WHITE "%s\n" RESET,argv[2]);
	printf(MAGENTA"OPERAND2 -> " RESET WHITE "%s\n" RESET,argv[3]);
	printf(GREEN"RESULT   -> "RESET);
	/* avoid printing -0 */
	if (result_sign && !(headR->data == 0))
    	printf(GREEN"-"RESET);

	printf(GREEN);
	print_list(headR);     // printing the result list.
	printf(RESET);
return SUCCESS;
}


