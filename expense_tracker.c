#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <time.h>

int main()
{
	int balance;
	int expense;
	int income;
	int operator;
	while(1) // menu loop
	{
		printf("1: Enter Expense\n2: Enter Income\n3: Exit\nEnter command: ");
		scanf("%d", &operator);

		if(operator == 1)
		{
			// code for entering expense
			printf("Enter the expense amount: ");
			scanf("%d", &expense);
			balance = balance - expense;
		}
		else if(operator == 2)
		{
			// code for entering incomee
			printf("Enter the income amount: ");
			scanf("%d", &income);
			balance = balance + income;
		}
		else if(operator == 3)
		{
			// exit program
			break;
		{
	}
	return 0;
}
