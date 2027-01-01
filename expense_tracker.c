#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 30
//un_id generator
int un_id_gen(void)
{
	static int Un_id = 1000;
	return Un_id++;
}

// date structure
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
	int amount;
	date Date;
}transaction;

// transaction history
typedef struct arr
{
	transaction arr[MAX_TRANSACTIONS];
	int count;
} transactionStorage;

// display transactions function
void displayTransactions(const transactionStorage *storage)
{
	if(storage->count == 0)
	{
		printf("No transactions made.\n");
    return;
	}
	for(int i = 0; i < storage->count;i++)
	{
		printf("Transaction ID: %d\n", storage->arr[i].Un_id);
		printf("Type: %s\n", storage->arr[i].type);
		printf("Amount: %d\n", storage->arr[i].amount);
    printf("Date: %02d-%02d-%04d\n",
    storage->arr[i].Date.dd,
    storage->arr[i].Date.mm,
    storage->arr[i].Date.yyyy);

		printf("\n------------------------------\n");
	}
}
// storeTransactions
int storeTransactions(transactionStorage* storage, const char *type, int amount, date today)
{
  if (storage->count >= MAX_TRANSACTIONS)
  {
    printf("Transaction is full.\n");
    return 0;
  }

  transaction* newTransaction = &storage->arr[storage->count];
  newTransaction->Un_id = un_id_gen();
  snprintf(newTransaction->type, sizeof newTransaction->type, "%s", type);
  newTransaction->amount = amount;
  newTransaction->Date = today;
	storage->count++;
  return 1;
}

// main
int main(void)
{
	time_t now = time(NULL);
	struct tm *current = localtime(&now);

  if (current == NULL) {
    printf("Could not determine today's date.\n");
    return 1;
  }
	date today = {
	.dd = current->tm_mday,
	.mm = current->tm_mon + 1,
	.yyyy = current->tm_year + 1900
  };
	transactionStorage storage ={0};
	int balance = 0;
	int operator;
  int amount;
	while(1) // menu loop
	{
		printf("\n1: Enter Transaction\n2: Show transactions\n3: Exit\nEnter command: ");
    if (scanf("%d", &operator) != 1) {
      printf("Invalid input. EXITING\n");
      break;
    }
  
		if(operator == 1)
		{
			printf("What type\n1: Expense\n2:Income\nEnter command: ");
      if (scanf("%d", &operator) != 1) {
      printf("Invalid input. EXITING\n");
      break;
      }

      if (operator != 1 && operator != 2) {
        printf("Invalid transaction type.\n");
        continue;
      }
      if(operator == 1)
			{
				// code for entering expense
				printf("Enter the expense amount: ");
				scanf(" %d", &amount);
				balance = balance - amount;
				char type[]= "expense";
				storeTransactions(&storage, type, amount, today);
			}

			else if(operator == 2)
			{
				// code for entering incomee
				printf("Enter the income amount: ");
				scanf(" %d", &amount);
				balance = balance + amount;
				char type[] = "income";
				storeTransactions(&storage, type, amount, today);
			}

		}
		else if(operator == 2)
		{
			// code to show transaction
			displayTransactions(&storage);
		}

		else if(operator == 3)
		{
			// exit program
			break;
		}
	}
	return 0;
}
