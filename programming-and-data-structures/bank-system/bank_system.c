#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ACC_FILE "accounts.dat"
#define INS_FILE "insurances.dat"

#define MAX_NAME 50
#define MAX_ADDR 100
#define MAX_PESEL 15
#define MAX_ACC_ID 20
#define MAX_REG 20

typedef struct {
    char acc_num[MAX_ACC_ID];
    char name[MAX_NAME];
    char surname[MAX_NAME];
    char address[MAX_ADDR];
    char pesel[MAX_PESEL];
    double balance;
} Account;

typedef struct {
    char acc_num[MAX_ACC_ID];
    char reg_num[MAX_REG];
    double price;
} Insurance;

void clear_buf() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int confirm_action() {
    char choice;
    printf("Are you sure you want to proceed? (y/n): ");
    scanf(" %c", &choice);
    clear_buf();
    return (tolower(choice) == 'y');
}

int get_next_id() {
    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) return 1;

    int count = 0;
    Account a;
    while (fread(&a, sizeof(Account), 1, f)) {
        count++;
    }
    fclose(f);
    return count + 1;
}

int check_pesel(char *p) {
    if (strlen(p) != 11) return 0;
    for (int i = 0; i < 11; i++) {
        if (!isdigit(p[i])) return 0;
    }
    return 1;
}

void create_acc() {
    Account a;

    printf("Name: ");
    scanf("%49s", a.name);

    printf("Surname: ");
    scanf("%49s", a.surname);
    clear_buf();

    printf("Address: ");
    fgets(a.address, sizeof(a.address), stdin);
    a.address[strcspn(a.address, "\n")] = 0;

    while (1) {
        printf("PESEL: ");
        scanf("%14s", a.pesel);
        if (check_pesel(a.pesel)) break;
        printf("Invalid PESEL format.\n");
    }

    printf("Initial balance: ");
    if (scanf("%lf", &a.balance) != 1) {
        printf("Invalid amount.\n");
        clear_buf();
        return;
    }

    sprintf(a.acc_num, "A%d", get_next_id());

    FILE *f = fopen(ACC_FILE, "ab");
    if (f) {
        fwrite(&a, sizeof(Account), 1, f);
        fclose(f);
        printf("Account created. ID: %s\n", a.acc_num);
    }
}

void show_ins(char *acc_num) {
    FILE *f = fopen(INS_FILE, "rb");
    if (!f) return;

    Insurance ins;
    int has_ins = 0;
    while (fread(&ins, sizeof(Insurance), 1, f)) {
        if (strcmp(ins.acc_num, acc_num) == 0) {
            if (!has_ins) printf("  Insurances:\n");
            printf("  - Reg: %s, Price: %.2f PLN\n", ins.reg_num, ins.price);
            has_ins = 1;
        }
    }
    fclose(f);
}

void list_accs() {
    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) {
        printf("No accounts to display.\n");
        return;
    }

    Account a;
    while (fread(&a, sizeof(Account), 1, f)) {
        printf("\n[%s] %s %s | %s | %s | %.2f PLN\n",
               a.acc_num, a.name, a.surname, a.address, a.pesel, a.balance);
        show_ins(a.acc_num);
    }
    fclose(f);
}

void search_acc() {
    printf("Search by (1:ID, 2:Name, 3:Surname, 4:PESEL, 5:Address): ");
    int choice;
    if (scanf("%d", &choice) != 1) {
        clear_buf();
        return;
    }
    clear_buf();

    char query[MAX_ADDR];
    printf("Enter search term: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = 0;

    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) return;

    Account a;
    int found = 0;
    while (fread(&a, sizeof(Account), 1, f)) {
        int match = 0;

        if (choice == 1 && strcmp(a.acc_num, query) == 0) match = 1;
        else if (choice == 2 && strcmp(a.name, query) == 0) match = 1;
        else if (choice == 3 && strcmp(a.surname, query) == 0) match = 1;
        else if (choice == 4 && strcmp(a.pesel, query) == 0) match = 1;
        else if (choice == 5 && strstr(a.address, query) != NULL) match = 1; // checks if string is inside address

        if (match) {
            printf("\nFound: [%s] %s %s | %s | %s | %.2f PLN\n",
                   a.acc_num, a.name, a.surname, a.address, a.pesel, a.balance);
            show_ins(a.acc_num);
            found = 1;
        }
    }
    if (!found) printf("No matches found.\n");
    fclose(f);
}

void modify_balance(int is_withdraw) {
    char num[MAX_ACC_ID];
    printf("Account ID: ");
    scanf("%19s", num);

    double amt;
    printf("Amount: ");
    if (scanf("%lf", &amt) != 1 || amt <= 0) {
        printf("Invalid amount.\n");
        clear_buf();
        return;
    }

    FILE *f = fopen(ACC_FILE, "rb+");
    if (!f) return;

    Account a;
    int found = 0;
    while (fread(&a, sizeof(Account), 1, f)) {
        if (strcmp(a.acc_num, num) == 0) {
            found = 1;

            if (is_withdraw && a.balance < amt) {
                printf("Insufficient funds.\n");
                break;
            }

            if (confirm_action()) {
                if (is_withdraw) a.balance -= amt;
                else a.balance += amt;

                // rewind file cursor exactly one struct backward to overwrite the correct person
                fseek(f, -sizeof(Account), SEEK_CUR);
                fwrite(&a, sizeof(Account), 1, f);
                printf("Success. New balance: %.2f PLN\n", a.balance);
            } else {
                printf("Operation cancelled.\n");
            }
            break;
        }
    }
    if (!found) printf("Account not found.\n");
    fclose(f);
}

void transfer() {
    char from[MAX_ACC_ID], to[MAX_ACC_ID];
    printf("From Account ID: ");
    scanf("%19s", from);
    printf("To Account ID: ");
    scanf("%19s", to);

    double amt;
    printf("Amount: ");
    if (scanf("%lf", &amt) != 1 || amt <= 0) {
        printf("Invalid amount.\n");
        clear_buf();
        return;
    }

    FILE *f = fopen(ACC_FILE, "rb+");
    if (!f) return;

    Account a;
    long pos_from = -1, pos_to = -1;
    double bal_from = 0;

    // drop ftell bookmarks to save the exact byte location of both accounts
    while (fread(&a, sizeof(Account), 1, f)) {
        if (strcmp(a.acc_num, from) == 0) {
            pos_from = ftell(f) - sizeof(Account);
            bal_from = a.balance;
        }
        if (strcmp(a.acc_num, to) == 0) {
            pos_to = ftell(f) - sizeof(Account);
        }
    }

    if (pos_from != -1 && pos_to != -1) {
        if (bal_from >= amt) {

            if (confirm_action()) {

                // update sender: jump to bookmark, deduct, jump back, overwrite
                fseek(f, pos_from, SEEK_SET);
                fread(&a, sizeof(Account), 1, f);
                a.balance -= amt;
                fseek(f, pos_from, SEEK_SET);
                fwrite(&a, sizeof(Account), 1, f);

                // update receiver
                fseek(f, pos_to, SEEK_SET);
                fread(&a, sizeof(Account), 1, f);
                a.balance += amt;
                fseek(f, pos_to, SEEK_SET);
                fwrite(&a, sizeof(Account), 1, f);

                printf("Transfer complete.\n");
            } else {
                printf("Transfer cancelled.\n");
            }
        } else {
            printf("Insufficient funds.\n");
        }
    } else {
        printf("One or both account IDs are invalid.\n");
    }
    fclose(f);
}

void add_ins() {
    Insurance ins;
    printf("Account ID: ");
    scanf("%19s", ins.acc_num);

    FILE *fa = fopen(ACC_FILE, "rb+");
    if (!fa) return;

    Account a;
    int found = 0;
    while (fread(&a, sizeof(Account), 1, fa)) {
        if (strcmp(a.acc_num, ins.acc_num) == 0) {
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Account not found.\n");
        fclose(fa);
        return;
    }

    printf("Car Registration: ");
    scanf("%19s", ins.reg_num);

    printf("Insurance Price: ");
    if (scanf("%lf", &ins.price) != 1 || ins.price <= 0) {
        printf("Invalid price.\n");
        clear_buf();
        fclose(fa);
        return;
    }

    if (a.balance < ins.price) {
        printf("Insufficient funds. Balance: %.2f PLN\n", a.balance);
        fclose(fa);
        return;
    }

    if (confirm_action()) {

        // deduct money, rewind cursor, overwrite account file
        a.balance -= ins.price;
        fseek(fa, -sizeof(Account), SEEK_CUR);
        fwrite(&a, sizeof(Account), 1, fa);

        FILE *f = fopen(INS_FILE, "ab");
        if (f) {
            fwrite(&ins, sizeof(Insurance), 1, f);
            fclose(f);
            printf("Insurance added! New account balance: %.2f PLN\n", a.balance);
        } else {
            printf("Error saving insurance to file.\n");
        }
    } else {
        printf("Operation cancelled.\n");
    }

    fclose(fa);
}

int main() {
    int choice;
    do {
        printf("\n--- BANKING SYSTEM ---\n");
        printf("1. Create account\n");
        printf("2. List accounts\n");
        printf("3. Search\n");
        printf("4. Deposit\n");
        printf("5. Withdraw\n");
        printf("6. Transfer\n");
        printf("7. Add Insurance\n");
        printf("0. Exit\n");
        printf("Select: ");

        if (scanf("%d", &choice) != 1) {
            choice = -1;
        }
        clear_buf();

        switch(choice) {
            case 1: create_acc(); break;
            case 2: list_accs(); break;
            case 3: search_acc(); break;
            case 4: modify_balance(0); break;
            case 5: modify_balance(1); break;
            case 6: transfer(); break;
            case 7: add_ins(); break;
            case 0: printf("Exiting system...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}