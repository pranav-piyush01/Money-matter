#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <time.h>


//un_id generator
int un_id_gen(void)
{
	int un_id;
	if (un_id == 0)
		un_id = 1000;
	else
		un_id = un_id +1;
	return un_id;
}

typedef struct Date
{
	int dd;
	int mm;
	int yyyy;
} date;

// transaction structure
typedef struct transaction
{
	int Un_id;
	char type[10];
	double amount;
	date Date;
}transaction;


int main()
{
	time_t now = time(NULL);
	struct tm *current = localtime(&now);

	date today;
	today.dd = current->tm_mday;
	today.mm = current->tm_mon + 1;
	today.yyyy = current->tm_year + 1900;

	double balance = 0.00;
	double expense;
	double income;
	int operator;
	while(1) // menu loop
	{
		printf("1: Enter Transaction\n2: Show transactions\n3: Exit\nEnter command: ");
		scanf("%d", &operator);

		if(operator == 1)
		{
			printf("What type 1: Expense\n2:Income\n Enter command: ");
			scanf("%d",&operator);
			if(operator == 1)
			{
				// code for entering expense
				printf("Enter the expense amount: ");
				scanf("%lf", &expense);
				balance = balance - expense;
				int un_id = un_id_gen();
				transaction currentTransaction =
				{
					.Un_id = un_id,
					.type = "expense",
					.amount = expense,
					.Date = today
				};
			}
			else if(operator == 2)
			{
				// code for entering incomee
				printf("Enter the income amount: ");
				scanf("%lf", &income);
				balance = balance + income;
				int un_id = un_id_gen();
				transaction currentTransaction =
				{
					.Un_id = un_id,
					.type = "Income",
					.amount = income,
					.Date = today
				};
			}
		}
		else if(operator == 2)
		{
			// code to show transaction
		}
		else if(operator == 3)
		{
			// exit program
			break;
		}
	}
	return 0;
}
