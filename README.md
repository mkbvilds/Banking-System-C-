# Banking System (C++)

A console banking program written in C++ as a university project.

## Features

- Create an account (name, ID number, phone number); the program issues an
  account number
- Log in with the account number
- Deposit, withdraw and save money
- Transfer money to another account
- Request a loan (one outstanding loan at a time)
- View account details and balance
- Account details are written to `<account number>_user_info.txt`

The code uses a `BankAccount` class with virtual methods for each operation.

## Build and run

```sh
g++ -std=c++17 -o bankingsys bankingsys.cpp
./bankingsys
```

Tested with clang++ on macOS. The program clears the screen with both
`clear` and `cls`, so one of them prints an error depending on your system.
