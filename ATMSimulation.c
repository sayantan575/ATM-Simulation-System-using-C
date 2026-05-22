#include <stdio.h>
#include <string.h>

#define PASSWORD 1234
#define MAX_TRANSACTIONS 100

float balance = 5000.0;
char transactionHistory[MAX_TRANSACTIONS][100];
int transactionCount = 0;

void addTransaction(char message[]) {
    if (transactionCount < MAX_TRANSACTIONS) {
        strcpy(transactionHistory[transactionCount], message);
        transactionCount++;
    }
}
void checkBalance() {
    printf("\nCurrent Balance: Rs %.2f\n", balance);

    char msg[100];
    sprintf(msg, "Checked Balance: Rs %.2f", balance);
    addTransaction(msg);
}

void depositMoney() {
    float amount;

    printf("\nEnter amount to deposit: ");
    scanf("%f", &amount);

    if (amount > 0) {
        balance += amount;

        printf("Rs %.2f deposited successfully.\n", amount);

        char msg[100];
        sprintf(msg, "Deposited: Rs %.2f", amount);
        addTransaction(msg);
    } else {
        printf("Invalid amount!\n");
    }
}

void withdrawMoney() {
    float amount;

    printf("\nEnter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    } 
    else if (amount > balance) {
        printf("Insufficient balance!\n");
    } 
    else {
        balance -= amount;

        printf("Rs %.2f withdrawn successfully.\n", amount);

        char msg[100];
        sprintf(msg, "Withdrawn: Rs %.2f", amount);
        addTransaction(msg);
    }
}

void transferFunds() {
    float amount;
    int accountNumber;

    printf("\nEnter receiver account number: ");
    scanf("%d", &accountNumber);

    printf("Enter amount to transfer: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
    } 
    else if (amount > balance) {
        printf("Insufficient balance!\n");
    } 
    else {
        balance -= amount;

        printf("Rs %.2f transferred to Account %d successfully.\n",
               amount, accountNumber);

        char msg[100];
        sprintf(msg, "Transferred Rs %.2f to Account %d",
                amount, accountNumber);
        addTransaction(msg);
    }
}

void viewTransactionHistory() {
    int i;

    printf("\n===== Transaction History =====\n");

    if (transactionCount == 0) {
        printf("No transactions available.\n");
    } else {
        for (i = 0; i < transactionCount; i++) {
            printf("%d. %s\n", i + 1, transactionHistory[i]);
        }
    }
}

int main() {
    int pin, choice;

    printf("===== ATM SIMULATION SYSTEM =====\n");

    printf("Enter 4-digit PIN: ");
    scanf("%d", &pin);

    if (pin != PASSWORD) {
        printf("Incorrect PIN! Access Denied.\n");
        return 0;
    }

    printf("Login Successful!\n");

    do {
        printf("\n===== MENU =====\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Funds\n");
        printf("5. Transaction History\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                checkBalance();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                transferFunds();
                break;

            case 5:
                viewTransactionHistory();
                break;

            case 6:
                printf("\nThank you for using the ATM.\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 6);

    return 0;
}