#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>   // added for random PIN generation

#define MAX_TRANSACTIONS 10

// Structure to store one transaction
typedef struct {
    char type[15];      // "Deposit", "Withdrawal", "Balance"
    float amount;
    float balanceAfter;
} Transaction;

// Function declarations
void showMenu();
int  validatePIN(int storedPIN);
void generatePIN(int *storedPIN);
void addTransaction(Transaction history[], int *count,
                    const char *type, float amount, float balanceAfter);
void showHistory(Transaction history[], int count);

int main() {
    int choice;
    float balance = 0.0f;
    int storedPIN = 0;
    int userTypeChoice;
    int hasPIN = 0;   // flag to check if PIN exists in this session

    Transaction history[MAX_TRANSACTIONS];
    int transactionCount = 0;

    printf("***** ATM TRANSACTION SIMULATION *****\n");

    // ----------- New / Existing user menu -----------
    while (1) {
        printf("\n--- USER TYPE SELECTION ---\n");
        printf("1. I am a NEW user (System will generate a PIN)\n");
        printf("2. I am an EXISTING user (Use already generated PIN)\n");
        printf("Enter your choice (1 or 2): ");

        if (scanf("%d", &userTypeChoice) != 1) {
            while (getchar() != '\n');  // clear invalid input
            printf("Invalid input. Please enter 1 or 2.\n");
            continue;
        }

        if (userTypeChoice == 1) {
            // New user: system generates a PIN
            generatePIN(&storedPIN);
            hasPIN = 1;
            break;  // go ahead to PIN validation and ATM menu
        } else if (userTypeChoice == 2) {
            // Existing user: only valid if PIN already exists in this run
            if (!hasPIN) {
                printf("\nNo existing PIN found in this session.\n");
                printf("Please choose NEW user first so that a PIN can be generated.\n");
            } else {
                printf("\nUsing existing saved PIN.\n");
                break;
            }
        } else {
            printf("Invalid choice. Please enter 1 or 2.\n");
        }
    }

    if (!hasPIN) {
        // Safety check, though logically we always set it for new user
        printf("\nNo PIN available. Exiting program.\n");
        return 0;
    }

    // ----------- Validate PIN before allowing access -----------
    if (!validatePIN(storedPIN)) {
        printf("\nToo many incorrect attempts. Exiting program.\n");
        return 0;
    }

    // ---------------- Main menu loop ----------------
    do {
        showMenu();
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            // Clear invalid input
            while (getchar() != '\n');
            printf("Invalid input. Please enter a valid number.\n");
            continue;
        }

        switch (choice) {
            case 1: // Balance Enquiry
                printf("\n--- Balance Enquiry ---\n");
                printf("Current Balance: %.2f\n", balance);
                addTransaction(history, &transactionCount,
                               "Balance", 0.0f, balance);
                break;

            case 2: { // Deposit
                float amount;
                printf("\n--- Deposit ---\n");
                printf("Enter amount to deposit: ");
                if (scanf("%f", &amount) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid amount.\n");
                    break;
                }
                if (amount <= 0) {
                    printf("Amount must be greater than zero.\n");
                } else {
                    balance += amount;
                    printf("Amount deposited successfully.\n");
                    printf("Updated Balance: %.2f\n", balance);
                    addTransaction(history, &transactionCount,
                                   "Deposit", amount, balance);
                }
                break;
            }

            case 3: { // Withdrawal
                float amount;
                printf("\n--- Withdrawal ---\n");
                printf("Enter amount to withdraw: ");
                if (scanf("%f", &amount) != 1) {
                    while (getchar() != '\n');
                    printf("Invalid amount.\n");
                    break;
                }
                if (amount <= 0) {
                    printf("Amount must be greater than zero.\n");
                } else if (amount > balance) {
                    printf("Insufficient balance. Transaction failed.\n");
                } else {
                    balance -= amount;
                    printf("Please collect your cash.\n");
                    printf("Updated Balance: %.2f\n", balance);
                    addTransaction(history, &transactionCount,
                                   "Withdrawal", amount, balance);
                }
                break;
            }

            case 4: // Transaction History
                printf("\n--- Transaction History ---\n");
                showHistory(history, transactionCount);
                break;

            case 5: // Exit
                printf("\nThank you for using the ATM Simulation. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}

// Function to display the main menu
void showMenu() {
    printf("\n========== ATM MENU ==========\n");
    printf("1. Balance Enquiry\n");
    printf("2. Deposit\n");
    printf("3. Withdrawal\n");
    printf("4. Transaction History\n");
    printf("5. Exit\n");
    printf("================================\n");
}

// Function to generate a 4-digit PIN for first-time user (system generated)
void generatePIN(int *storedPIN) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random 4-digit PIN between 1000 and 9999
    *storedPIN = (rand() % 9000) + 1000;

    printf("\n--- NEW USER: PIN GENERATION ---\n");
    printf("Your system-generated 4-digit PIN is: %d\n", *storedPIN);
    printf("Please remember this PIN. From now on you are an EXISTING user.\n");
}

// Function to validate the PIN during login
int validatePIN(int storedPIN) {
    int enteredPIN;
    int attempts = 0;
    printf("\n--- PIN Validation ---\n");
    while (attempts < 3) {
        printf("Enter your 4-digit PIN: ");
        if (scanf("%d", &enteredPIN) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter digits only.\n");
            attempts++;
            continue;
        }

        if (enteredPIN == storedPIN) {
            printf("PIN verified successfully. Login successful.\n");
            return 1;
        } else {
            attempts++;
            printf("Incorrect PIN. Attempts left: %d\n", 3 - attempts);
        }
    }
    return 0;
}

// Function to add a transaction to history
void addTransaction(Transaction history[], int *count,
                    const char *type, float amount, float balanceAfter) {
    int i;

    // If history is full, shift left to make room for new transaction
    if (*count == MAX_TRANSACTIONS) {
        for (i = 1; i < MAX_TRANSACTIONS; i++) {
            history[i - 1] = history[i];
        }
        *count = MAX_TRANSACTIONS - 1;
    }

    strcpy(history[*count].type, type);
    history[*count].amount = amount;
    history[*count].balanceAfter = balanceAfter;
    (*count)++;
}

// Function to display transaction history
void showHistory(Transaction history[], int count) {
    int i;
    if (count == 0) {
        printf("No transactions to display.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        printf("%d. %-10s  Amount: %.2f  Balance After: %.2f\n",
               i + 1,
               history[i].type,
               history[i].amount,
               history[i].balanceAfter);
    }
}