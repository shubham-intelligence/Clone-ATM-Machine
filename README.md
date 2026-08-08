# ATM Transaction Simulator in C

A lightweight, terminal-based ATM transaction simulator written in C. This program demonstrates foundational C programming concepts including structure handling, memory array shifts, user input validation, and PIN generation using pseudorandom numbers.

---

## Features

* **User Authentication & PIN Management**:
* System-generated 4-digit PIN for first-time users using `rand()`.
* PIN verification with up to 3 failed attempts before session termination.


* **Core Banking Operations**:
* **Balance Enquiry**: View current account balance.
* **Deposit**: Update account balance with positive input checking.
* **Withdrawal**: Includes logic checks for negative inputs and insufficient funds.


* **Transaction History**:
* Tracks up to 10 recent transactions using an array of `struct`s.
* Employs a sliding window shift mechanism so the most recent operations are preserved when history reaches capacity.


* **Robust Input Handling**:
* Uses input stream flushing (`while (getchar() != '\n');`) to safely clear non-numeric inputs and prevent infinite loops.



---

## Getting Started

### Prerequisites

You need a C compiler installed on your system:

* **Linux/macOS**: `gcc` or `clang`
* **Windows**: MinGW, GCC via WSL, or MSVC (Visual Studio)

### Compilation & Execution

1. **Clone the repository**:
```bash
git clone https://github.com/your-username/atm-simulation-c.git
cd atm-simulation-c

```


2. **Compile the program**:
```bash
gcc -o atm_simulation main.c

```


3. **Run the executable**:
* **Linux/macOS**:
```bash
./atm_simulation

```


* **Windows**:
```cmd
atm_simulation.exe

```





---

## Code Overview

| Component | Responsibility |
| --- | --- |
| `main()` | Controls session state, user login loop, and menu navigation. |
| `generatePIN()` | Seeds `srand()` with system time (`time(NULL)`) to yield a 4-digit numeric key ($1000 \le \text{PIN} \le 9999$). |
| `validatePIN()` | Handles login authentication and attempt limits. |
| `addTransaction()` | Inserts a transaction record; shifts elements left when array reaches `MAX_TRANSACTIONS`. |
| `showHistory()` | Outputs formatted log of completed transactions. |

---

## Sample Execution

```text
***** ATM TRANSACTION SIMULATION *****

--- USER TYPE SELECTION ---
1. I am a NEW user (System will generate a PIN)
2. I am an EXISTING user (Use already generated PIN)
Enter your choice (1 or 2): 1

--- NEW USER: PIN GENERATION ---
Your system-generated 4-digit PIN is: 4829
Please remember this PIN. From now on you are an EXISTING user.

--- PIN Validation ---
Enter your 4-digit PIN: 4829
PIN verified successfully. Login successful.

========== ATM MENU ==========
1. Balance Enquiry
2. Deposit
3. Withdrawal
4. Transaction History
5. Exit
==============================

```

---

## Future Improvements

* File I/O persistence (`fread`/`fwrite` or standard ASCII logs) to maintain user balance and PIN across multiple runtime executions.
* Allow users to set a custom PIN instead of relying solely on random generation.
* Multi-account support with unique account numbers.
