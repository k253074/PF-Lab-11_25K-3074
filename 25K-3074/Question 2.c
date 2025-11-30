#include <stdio.h>
#include <string.h>

struct Transaction {
    char date[20];
    char type[20];   
    float amount;
};

struct BankAccount {
    char name[50];
    int accNumber;
    char accType[20];
    float balance;
    float interestRate;
    float minBalance;

    char creationDate[20];
    char lastTransactionDate[20];

    struct Transaction history[100];  
    int transCount;
};

void setAccountRules(struct BankAccount *acc) {
    if (strcmp(acc->accType, "Savings") == 0) {
        acc->minBalance = 1000;
        acc->interestRate = 4;
    }
    else if (strcmp(acc->accType, "Current") == 0) {
        acc->minBalance = 5000;
        acc->interestRate = 0;
    }
    else if (strcmp(acc->accType, "Fixed") == 0) {
        acc->minBalance = 10000;
        acc->interestRate = 7;
    }
}

void addTransaction(struct BankAccount *acc, char type[], float amount, char date[]) {
    strcpy(acc->history[acc->transCount].type, type);
    strcpy(acc->history[acc->transCount].date, date);
    acc->history[acc->transCount].amount = amount;

    strcpy(acc->lastTransactionDate, date);

    acc->transCount++;
}

void createAccount(struct BankAccount *acc) {
    printf("\nEnter Account Holder Name: ");
    scanf(" %[^\n]", acc->name);

    printf("Enter Account Number: ");
    scanf("%d", &acc->accNumber);

    int typeChoice;
    printf("\nAccount Type:\n1. Savings\n2. Current\n3. Fixed Deposit\nEnter choice: ");
    scanf("%d", &typeChoice);

    if (typeChoice == 1) strcpy(acc->accType, "Savings");
    else if (typeChoice == 2) strcpy(acc->accType, "Current");
    else strcpy(acc->accType, "Fixed");

    setAccountRules(acc);

    do {
        printf("Enter Initial Deposit (Minimum %.2f): ", acc->minBalance);
        scanf("%f", &acc->balance);
    } while (acc->balance < acc->minBalance);

    printf("Enter Account Creation Date (DD-MM-YYYY): ");
    scanf("%s", acc->creationDate);

    strcpy(acc->lastTransactionDate, acc->creationDate);

    acc->transCount = 0;

    printf("\nAccount Created Successfully!\n");
}

void deposit(struct BankAccount *acc) {
    float amount;
    char date[20];

    printf("\nEnter Deposit Amount: ");
    scanf("%f", &amount);

    printf("Enter Date of Transaction (DD-MM-YYYY): ");
    scanf("%s", date);

    acc->balance += amount;
    addTransaction(acc, "Deposit", amount, date);

    printf("Amount Deposited Successfully!\n");
}

void withdraw(struct BankAccount *acc) {
    float amount;
    char date[20];

    printf("\nEnter Withdrawal Amount: ");
    scanf("%f", &amount);

    if (acc->balance - amount < acc->minBalance) {
        printf("? Minimum balance rule violated! Withdrawal denied.\n");
        return;
    }

    printf("Enter Date of Transaction (DD-MM-YYYY): ");
    scanf("%s", date);

    acc->balance -= amount;
    addTransaction(acc, "Withdrawal", amount, date);

    printf("Withdrawal Successful!\n");
}

void showAccountDetails(struct BankAccount acc) {
    printf("\n--- Account Details ---\n");
    printf("Name: %s\n", acc.name);
    printf("Account Number: %d\n", acc.accNumber);
    printf("Type: %s\n", acc.accType);
    printf("Balance: %.2f\n", acc.balance);
    printf("Interest Rate: %.2f%%\n", acc.interestRate);
    printf("Minimum Balance: %.2f\n", acc.minBalance);
    printf("Created On: %s\n", acc.creationDate);
    printf("Last Transaction Date: %s\n", acc.lastTransactionDate);
}

void showTransactionHistory(struct BankAccount acc) {
	int i;
    printf("\n--- Transaction History ---\n");

    if (acc.transCount == 0) {
        printf("No Transactions Yet.\n");
        return;
    }

    for (i = 0; i < acc.transCount; i++) {
        printf("\nDate: %s", acc.history[i].date);
        printf("\nType: %s", acc.history[i].type);
        printf("\nAmount: %.2f\n", acc.history[i].amount);
    }
}

int main() {
    struct BankAccount acc;
    int choice;

    createAccount(&acc);

    while (1) {
        printf("\n======= BANK MENU =======\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Show Account Details\n");
        printf("4. Show Transaction History\n");
        printf("5. Exit\n");

        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit(&acc); break;
            case 2: withdraw(&acc); break;
            case 3: showAccountDetails(acc); break;
            case 4: showTransactionHistory(acc); break;
            case 5: return 0;
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}

