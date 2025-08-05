#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRANS 5

struct Account {
    int acc_no;
    char name[50];
    int pin;
    float balance;
    char transactions[MAX_TRANS][100];
    int trans_count;
};

void menu();
int login(struct Account *users, int n);
void check_balance(struct Account *user);
void deposit(struct Account *user);
void withdraw(struct Account *user);
void change_pin(struct Account *user);
void show_mini_statement(struct Account *user);
void add_transaction(struct Account *user, const char *desc);

void menu() {
    printf("\n--- ATM Menu ---\n");
    printf("1. Check Balance\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Change PIN\n");
    printf("5. Mini Statement\n");
    printf("6. Exit\n");
}

int login(struct Account *users, int n) {
    int pin, tries = 0;
    while (tries < 3) {
        printf("Enter 4-digit PIN: ");
        scanf("%d", &pin);
        for (int i = 0; i < n; i++) {
            if (users[i].pin == pin) {
                printf("Welcome, %s!\n", users[i].name);
                return i;
            }
        }
        printf("Wrong PIN.\n");
        tries++;
    }
    return -1;
}

void check_balance(struct Account *user) {
    printf("Balance: %d\n", (int)user->balance);
    add_transaction(user, "Checked Balance");
}

void deposit(struct Account *user) {
    float amt;
    printf("Enter deposit amount: ");
    scanf("%f", &amt);
    if (amt > 0) {
        user->balance += amt;
        printf("Deposited %d\n", (int)amt);
        char msg[100];
        sprintf(msg, "Deposited %d", (int)amt);
        add_transaction(user, msg);
    } else {
        printf("Invalid amount.\n");
    }
}

void withdraw(struct Account *user) {
    float amt;
    printf("Enter withdrawal amount: ");
    scanf("%f", &amt);
    if (amt > 0 && amt <= user->balance) {
        user->balance -= amt;
        printf("Withdrawn %d\n", (int)amt);
        char msg[100];
        sprintf(msg, "Withdrawn %d", (int)amt);
        add_transaction(user, msg);
    } else {
        printf("Invalid or insufficient amount.\n");
    }
}

void change_pin(struct Account *user) {
    int old, new_pin;
    printf("Enter old PIN: ");
    scanf("%d", &old);
    if (old == user->pin) {
        printf("Enter new 4-digit PIN: ");
        scanf("%d", &new_pin);
        if (new_pin >= 1000 && new_pin <= 9999) {
            user->pin = new_pin;
            printf("PIN changed successfully.\n");
            add_transaction(user, "PIN Changed");
        } else {
            printf("PIN must be 4 digits.\n");
        }
    } else {
        printf("Incorrect old PIN.\n");
    }
}

void show_mini_statement(struct Account *user) {
    printf("--- Last Transactions ---\n");
    for (int i = 0; i < user->trans_count; i++) {
        printf("%d. %s\n", i + 1, user->transactions[i]);
    }
}

void add_transaction(struct Account *user, const char *desc) {
    if (user->trans_count < MAX_TRANS) {
        strcpy(user->transactions[user->trans_count++], desc);
    } else {
        for (int i = 1; i < MAX_TRANS; i++) {
            strcpy(user->transactions[i - 1], user->transactions[i]);
        }
        strcpy(user->transactions[MAX_TRANS - 1], desc);
    }
}

int main() {
    int n = 2;
    struct Account users[2] = {
        {101, "Nikita", 1111, 5000.0, {}, 0},
        {102, "Mohit", 2222, 3000.0, {}, 0}
    };

    int userIndex = login(users, n);
    if (userIndex == -1) {
        printf("Too many failed attempts.\n");
        return 0;
    }

    int choice;
    do {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: check_balance(&users[userIndex]); break;
            case 2: deposit(&users[userIndex]); break;
            case 3: withdraw(&users[userIndex]); break;
            case 4: change_pin(&users[userIndex]); break;
            case 5: show_mini_statement(&users[userIndex]); break;
            case 6: printf("Exiting. Thank you!\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 6);

    return 0;
}
