# Bank Management System

A Windows console application for maintaining bank client records, managing operator accounts, and performing basic balance operations. The project is implemented in C++ with model classes, static console screens, and local text-file persistence. It is an educational example, not production banking software.

## Capabilities

- Authenticate operators using a username and password, with up to three failed attempts per login screen.
- List, add, find, update, and delete client records.
- Deposit, withdraw, transfer between clients, and view client and total balances.
- List, add, find, update, and delete operator accounts, and assign access flags.
- Review successful-login and transfer records.

## Application Structure

`main.cpp` repeatedly displays `clsLoginScreen::ShowLoginScreen()`. A successful login opens `clsMainMenuScreen`; logging out clears the global `CurrentUser` in `clsGlobal.h`, and the outer loop presents the login screen again.

### Models and shared state

- `clsPerson` stores first name, last name, email, and phone, and provides setters/getters and `FullName()`.
- `clsBankClient : clsPerson` stores account number, PIN, and a `float` balance. Its `Find()` overloads, `IsClientExist()`, `GetClientsList()`, `Save()`, and `Delete()` provide record access and persistence. `Deposit()`, `Withdraw()`, `Transfer()`, and `GetTotalBalances()` implement the balance operations. Transfer history is read through `GetTransferLoginRegistersList()`.
- `clsUser : clsPerson` stores username, password, and an integer permission mask. `Find()`, `GetUsersList()`, `Save()`, and `Delete()` manage user records; `CheckAccessPermission()` evaluates an access flag. Login audit records are appended with `AddToLoginFile()` and read by `GetLoginRegistersList()`.
- `clsGlobal.h` defines the process-wide `CurrentUser`, used by screens for identity and access checks.

### Screens and navigation

`clsScreen` provides the shared header and `CheckAccessRight()` guard. `clsLoginScreen` authenticates and appends a login record after successful authentication. `clsMainMenuScreen` routes to client operations, transactions, user management, login history, or logout.

Client screens are `clsListClientsScreen`, `clsAddNewClientScreen`, `clsDeleteClientScreen`, `clsUpdateClientScreen`, and `clsFindClientScreen`. `clsTransactionsScreen` opens `clsDepositScreen`, `clsWithdrawScreen`, `clsTotalBalancesScreen`, `clsTransferScreen`, and `clsTransferLogScreen`. `clsManageUsersScreen` opens `clsListUsersScreen`, `clsAddNewUserScreen`, `clsDeleteUserScreen`, `clsUpdateUserScreen`, and `clsFindUserScreen`. `clsLoginRegisterScreen` displays the successful-login audit list.

### Supporting utilities

- `clsDate` handles date conversion, calendar operations, and the system date/time used in audit records.
- `clsString` provides string transformations, splitting, joining, and delimiter-based parsing.
- `clsInputValidate` reads console strings and numeric values and checks numeric ranges and dates.
- `clsUtil` contains random-value helpers, simple character-shift text encoding helpers, and `NumberToText()` for the total-balances display.

## Permissions

`clsUser::enPermissions` assigns a distinct power-of-two value to each capability. Selected values are combined into the integer stored in `Users.txt`:

| Flag | Value | Screen access |
| --- | ---: | --- |
| `pShowClientsList` | 1 | Client list |
| `pAddNewClient` | 2 | Add client |
| `pDeleteClient` | 4 | Delete client |
| `pUpdateClient` | 8 | Update client |
| `pFindClient` | 16 | Find client |
| `pTransactions` | 32 | Transactions submenu and its operations, including transfer history |
| `pManageUsers` | 64 | User-management submenu |
| `eAll` | -1 | Full access (special sentinel) |

For example, list plus find plus transactions is `1 + 16 + 32 = 49`. `CheckAccessPermission()` checks a requested flag with a bitwise AND; `-1` is handled separately as full access. The add/update user screens prompt for each flag and use `-1` for full access.

The guards are applied at the individual client screens and at the transactions and user-management submenu entry points. In the current implementation, login-register viewing and the individual user CRUD screens do not each perform their own permission check; user CRUD is normally reached through the guarded user-management menu. Treat this as application-level menu control, not a hardened security boundary.

## Local Data and Persistence

The application opens data files by relative path in its **current working directory**. Run it from the project directory, or ensure the data files are present in the working directory. Records use the literal delimiter `#//#`, one record per line. There is no database, encryption, or separate deposit/withdraw transaction ledger.

| File | Serialized fields | Behavior |
| --- | --- | --- |
| `Clients.txt` | First name, last name, email, phone, account number, PIN, balance | Client records. New records append; updates rewrite the file; deletion rewrites it without the selected record. |
| `Users.txt` | First name, last name, email, phone, username, password, permissions integer | Operator records. New records append; updates rewrite the file; deletion rewrites it without the selected record. |
| `LoginRegister.txt` | Local date/time, username, password, permissions integer | Successful logins append a record; the login-register screen reads the records. Failed login attempts are not logged. |
| `TransferLog.txt` | Source account, destination account, amount, source balance after transfer, destination balance after transfer, local date/time, operator username | Successful transfers append a record. Deposits and withdrawals do not create entries in this log. |

Updates and deletes load records into memory and rewrite the corresponding file. These simple file operations are not transactional, and the transfer operation is not an atomic database transaction.

### Sensitive local files

The included local data and logs contain personal details and plaintext credentials. They are ignored by Git so they are not published with the source. Keep them private, do not use real credentials, and do not commit them. To start with clean application data, create empty `Clients.txt`, `Users.txt`, `LoginRegister.txt`, and `TransferLog.txt` files in the working directory, then add an initial operator record to `Users.txt` using the field order above and a permissions value of `-1`. Passwords and client PINs are stored and displayed as plaintext; the login audit also records the password. This implementation is not suitable for real accounts or sensitive financial data.

## Build and Run (Windows)

The project has no third-party library dependencies. It uses standard C++ headers and Windows console commands (`cls` and `pause>0`), so run it in a Windows console. With MinGW-w64 installed, open a terminal in the project directory and run:

```powershell
g++ -std=c++11 main.cpp -o BankManagementSystem.exe
BankManagementSystem.exe
```

Alternatively, open `main.cpp` in Visual Studio and build it as a console application. Ensure the runtime text files are in the process working directory.

## Author

**Eng. Ahmed**  
GitHub: [ahmedjahmed24](https://github.com/ahmedjahmed24)