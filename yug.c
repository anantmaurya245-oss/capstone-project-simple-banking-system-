#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

char Name[50];
int deposit_amount, withdraw_amount, transfer_amount;
int amount = 10000, acc_no;

void menu();
void deposit_money();
void withdraw_money();
void check_balance();
void account_details();
void transaction_details();
void transfer_money();
void calculate_interest();

int main() {
    int choice;
    
    printf("Enter Your Name: ");
    fgets(Name, sizeof(Name), stdin);
    Name[strcspn(Name, "\n")] = 0; 
    
    printf("Enter Your Account Number: ");
    scanf("%d", &acc_no);

    while (1) {
        menu();
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: deposit_money(); break;
            case 2: withdraw_money(); break;
            case 3: check_balance(); break;
            case 4: transfer_money(); break;
            case 5: account_details(); break;
            case 6: transaction_details(); break;
            case 7: calculate_interest(); break;
            case 8: 
                printf("Are you sure you want to exit? (y/n): ");
                char confirm;
                scanf(" %c", &confirm);
                if (confirm == 'y' || confirm == 'Y') {
                    printf("Thank you for using our Banking System!\n");
                    exit(0);
                }
                break;
            default: printf("Invalid Choice! Try again.\n");
        }
    }
    return 0;
}

void menu() {
    printf("\n===== MAIN MENU =====\n");
    printf("1. Deposit Amount\n");
    printf("2. Withdraw Amount\n");
    printf("3. Check Balance\n");
    printf("4. Transfer Money\n");
    printf("5. Account Details\n");
    printf("6. Transaction Details\n");
    printf("7. Calculate Interest\n");
    printf("8. Exit\n");
    printf("=====================\n");
}

void deposit_money() {
    time_t tn; time(&tn);
    FILE *ptr = fopen("account.txt", "a");

    printf("Enter Amount to Deposit: ");
    scanf("%d", &deposit_amount);
    amount += deposit_amount;

    printf("Amount Deposited Successfully!\n");
    printf(" Current Balance: %d\n", amount);

    fprintf(ptr, "Rs %d deposited | Date/Time: %s", deposit_amount, ctime(&tn));
    fclose(ptr);
}

void withdraw_money() {
    time_t tn; time(&tn);
    FILE *ptr = fopen("account.txt", "a");

    printf("Enter Amount to Withdraw: ");
    scanf("%d", &withdraw_amount);

    if (withdraw_amount > amount) {
        printf("⚠️ Insufficient Balance!\n");
    } else {
        amount -= withdraw_amount;
        printf("Amount Withdrawn Successfully!\n");
        printf(" Current Balance: %d\n", amount);
        fprintf(ptr, "Rs %d withdrawn | Date/Time: %s", withdraw_amount, ctime(&tn));
    }
    fclose(ptr);
}

void check_balance() {
    printf(" Current Balance: %d\n", amount);
}

void account_details() {
    printf("\n===== ACCOUNT DETAILS =====\n");
    printf(" Account Holder Name: %s\n", Name);
    printf(" Account Number: %d\n", acc_no);
    printf(" Current Balance: %d\n", amount);
    printf("===========================\n");
}

void transaction_details() {
    char line[200];
    char history[50][200]; 
    int count = 0;

    FILE *ptr = fopen("account.txt", "r");
    if (ptr == NULL) {
        printf("No transactions yet.\n");
        return;
    }

    while (fgets(line, sizeof(line), ptr)) {
        strcpy(history[count % 50], line); 
        count++;
    }
    fclose(ptr);

    printf("\n===== LAST TRANSACTIONS =====\n");
    int start = (count > 5) ? count - 5 : 0;
    for (int i = start; i < count; i++) {
        printf("%s", history[i % 50]);
    }
    printf("=============================\n");

}

void transfer_money() {
    int receiver_acc;
    time_t tn; time(&tn);
    FILE *ptr = fopen("account.txt", "a");

    printf("Enter Receiver Account Number: ");
    scanf("%d", &receiver_acc);
    printf("Enter Amount to Transfer: ");
    scanf("%d", &transfer_amount);

    if (transfer_amount > amount) {
        printf("⚠️ Insufficient Balance for Transfer!\n");
    } else {
        amount -= transfer_amount;
        printf("Rs %d transferred to Account %d successfully!\n", transfer_amount, receiver_acc);
        printf(" Current Balance: %d\n", amount);
        fprintf(ptr, "Rs %d transferred to Acc %d | Date/Time: %s", transfer_amount, receiver_acc, ctime(&tn));
    }
    fclose(ptr);
}

void calculate_interest() {
    float rate, time_period, interest;
    printf("Enter Annual Interest Rate (%%): ");
    scanf("%f", &rate);
    printf("Enter Time Period (in years): ");
    scanf("%f", &time_period);

    interest = (amount * rate * time_period) / 100;
    printf(" Estimated Interest: %.2f\n", interest);
    printf(" Balance after %.1f years: %.2f\n", time_period, amount + interest);
}