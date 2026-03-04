#include "apc.h"

// Function definitions
int insert_first(node **head, node **tail, int data)
{
    node *new=malloc(sizeof(node));
    if(!new)
        return FAILURE;
    new->data=data;
    new->prev=NULL;
    new->next=NULL;
    if(*head==NULL)
        *head=*tail=new;
    else
    {
        new->next=*head;
        (*head)->prev=new;
        *head=new;
    }
    return SUCCESS;
}
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof (node));
	if (!new)
		return FAILURE;
	new -> data = data;
	new -> prev = NULL;
	new -> next = NULL;
	if (!*head && !*tail)
	{
		*head = *tail = new;
		return SUCCESS;
	}
	new -> prev = *tail;
	(*tail) -> next = new;
	*tail = new;
	return SUCCESS;
}
int delete_list(node **head, node **tail)
{
    if(*head == NULL)
        return FAILURE;
    node *temp=*head;
    while(temp)
    {
        if(*head==*tail)
            *head=*tail=NULL;
        else
        {
            *head=temp->next;
            (*head)->prev=NULL;
        }
        temp=temp->next;
    }
    free(temp);
    return SUCCESS;
}
void print_list(node *head)
{
    /* Checking the list is empty or not */
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (head)
	    {
		    printf("%d", head -> data);    // Printing the list
            head = head -> next;           // Traversing forward
	    }
        printf("\n");
    }
}

void create_list(char *opr, node **head, node **tail)    //creating a list with operand argv[1] and argv[3], head and tail will be NULL
{
    int i=0,dig = 0;
    if(opr[i] == '+' || opr[i] == '-')
        i++;
    while(opr[i])        // getting one digit at a time
    {
        dig=opr[i]-'0';   // atoi, the opr[i] will be ASCII value ex. 1=> 49 which is, dig = 49-48 => 1.If digit=8 => dig=56-48 => 8
        insert_last(head, tail, dig);   //inserting the digit from the tail side of the list and the next coming digits will be coming from the tail and the present digits will be pushed towards the head.
        i++;       //incrementing the i value to traverse through the digits of argv[1] and argv[3].
    }
}

int cla_validation(int argc, char *argv[])
{
    int i;
    if(argc>4 || argc<4)    // the no.of operands in CLA must be only 4
	{
		printf(RED"Insufficient arguments\n"RESET);
        printf(RED"Usage: a.out operand1 operator operand2\n"RESET);
		return FAILURE;
	}
	else
    {
        i=0;
        if(argv[1][i] == '+' || argv[1][i] == '-')
            i++;
        while(argv[1][i])
        {
            if(argv[1][i] >= '0' && argv[1][i] <= '9')
                i++;
            else
            {
                printf("Operand 1 contains non digits");
                return FAILURE;
            }
        }
        i=0;
        if(argv[3][i] == '+' || argv[3][i] == '-')
            i++;
        while(argv[3][i])
        {
            if(argv[3][i] >= '0' && argv[3][i] <= '9')
                i++;
            else
            {
                printf("Operand 2 contains non digits");
                return FAILURE;
            }
        }
        return SUCCESS;
    }
}

int list_len(node *head)     // finding the list length which will be used in the compare_list fn. for subtraction
{
    int count=0;
    while(head)     // starting from the head till the pointer reaches NULL
    {
        count++;
        head = head->next;   // traversing the pointer to next
    }
    return count;
}

int compare_list(node *head1, node *head2)     // comparing the two lists according to the length of the lists and number digit by digit
{
    int len1 = list_len(head1);    // length of operand 1
    int len2 = list_len(head2);    // length of operand 2
    node *temp1 = head1;     // using temp pointers for traversing, they will start from head
    node *temp2 = head2;
    if(len1>len2)         // bigger the length, bigger the value of the number. If num1 is bigger then that number will be passed first to the subtraction fn. in the main, under switch.
    {
        return OPERAND1;
    }
    else if(len1<len2)    // if num2 is bigger then that number will be passed first to the subtraction fn. in the main, under switch.
    {
        return OPERAND2;
    }
    else         // if both the length of the lists(numbers) is same, we need to check which value is bigger by checking digit by digit.
    {
        while(temp1 != NULL || temp2 != NULL)  // if any one list reaches NULL then the while loop exits
        {
            if(temp1->data > temp2->data)    // if first digit of num1 is bigger than the num2 then, the value will also be bigger than num2.So, returning num1.
            {
                return OPERAND1;
            }
            else if(temp1->data < temp2->data)   // if 1st digit of num2 is bigger than the num1 then, the value will also be bigger than num1,So, returning num2.
            {
                return OPERAND2;
            }
            else     // if both the digits are same then just move the pointers to next digit, to check.
            {
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
        }
        return SAME;     // if the length of the list1 and list2 is same and also all the digits (which means both are same numbers), then SAME macro will be returned.
    }
}

void remove_pre_zeros(node **head)
{

    /* Remove leading zeros but keep one node */
    while ((*head)->data == 0)
    {
        if ((*head)->next==NULL)    // if zero is given as the input.
            return;
        *head = (*head)->next;
        free((*head)->prev );
        (*head)->prev = NULL;
    }
}