# Bank Management System

A Windows console application written in C++ to manage bank clients, operator accounts, access permissions, balance operations, and audit records using local text files.

> Educational project for practicing C++ OOP and file handling. It is not production banking software and must not be used with real credentials or financial data.

## Features

- Operator login with up to three attempts per login screen and a `CurrentUser` session.
- Client listing, creation, search, update, and deletion through `clsBankClient` screens.
- Deposits, withdrawals, client-to-client transfers, and total-balance reporting with `NumberToText()`.
- Operator account management and configurable permission flags through `clsUser`.
- Successful-login and successful-transfer history screens.

## Architecture

`main.cpp` loops over `clsLoginScreen::ShowLoginScreen()`. A successful login enters `clsMainMenuScreen`; logout clears `CurrentUser` (declared in `clsGlobal.h`) so the loop returns to login.

| Area | Main classes | Responsibility |
| --- | --- | --- |
| Models | `clsPerson`, `clsBankClient`, `clsUser` | Shared contact fields; client and operator records; persistence and domain operations. `clsBankClient` inherits from `clsPerson`, as does `clsUser`. |
| Session and screens | `clsGlobal`, `clsScreen`, `clsLoginScreen`, `clsMainMenuScreen` | Current operator, common screen header/access check, authentication, and menu navigation. |
| Client screens | `clsListClientsScreen`, `clsAddNewClientScreen`, `clsFindClientScreen`, `clsUpdateClientScreen`, `clsDeleteClientScreen` | Client lookup and maintenance. |
| Transaction screens | `clsTransactionsScreen`, `clsDepositScreen`, `clsWithdrawScreen`, `clsTransferScreen`, `clsTotalBalancesScreen`, `clsTransferLogScreen` | Balance operations, totals, and transfer history. |
| User and audit screens | `clsManageUsersScreen`, `clsListUsersScreen`, `clsAddNewUserScreen`, `clsFindUserScreen`, `clsUpdateUserScreen`, `clsDeleteUserScreen`, `clsLoginRegisterScreen` | Operator maintenance and successful-login history. |
| Utilities | `clsDate`, `clsString`, `clsInputValidate`, `clsUtil` | Date/time, text parsing and transformations, console input checks, and helpers including `NumberToText()`. |

`clsBankClient` exposes `Find()`, `IsClientExist()`, `GetClientsList()`, `Save()`, `Delete()`, `Deposit()`, `Withdraw()`, `Transfer()`, and `GetTotalBalances()`. `clsUser` provides corresponding find/list/save/delete operations, `CheckAccessPermission()`, and login-register accessors.

## Permissions

`clsUser::enPermissions` uses distinct bit flags stored as an integer in `Users.txt`. A user may have multiple permissions combined; `CheckAccessPermission()` checks a requested flag with bitwise AND. `-1` is a special full-access value and `0` grants no listed permissions.

| Flag | Value | Scope |
| --- | ---: | --- |
| `pShowClientsList` | 1 | List clients |
| `pAddNewClient` | 2 | Add a client |
| `pDeleteClient` | 4 | Delete a client |
| `pUpdateClient` | 8 | Update a client |
| `pFindClient` | 16 | Find a client |
| `pTransactions` | 32 | Transactions submenu and its operations |
| `pManageUsers` | 64 | User-management submenu |
| `eAll` | -1 | Full access |

Example: `1 + 16 + 32 = 49` grants client listing, client search, and transactions.

**Access-control note:** Client screens check their respective flags; the transactions and user-management screens check permission at their submenu entry points. The login-register screen and individual user CRUD screens do not each perform a separate check. This is menu-level access control, not a security boundary.

## Data Files

Records use `#//#` as a delimiter, one record per line. Files are opened relative to the process working directory. New client/user records and audit entries append; client/user updates rewrite the relevant file. Deletion rewrites the file without the selected record. There is no database or separate deposit/withdraw ledger, and transfers are not an atomic database transaction.

| File | Fields, in stored order | Purpose |
| --- | --- | --- |
| `Clients.txt` | First name, last name, email, phone, account number, PIN, balance | Client records and balances. |
| `Users.txt` | First name, last name, email, phone, username, password, permissions integer | Operator records and access flags. |
| `LoginRegister.txt` | Local date/time, username, password, permissions integer | Successful login audit. Failed attempts are not logged. |
| `TransferLog.txt` | Source account, destination account, amount, source balance after transfer, destination balance after transfer, local date/time, operator username | Successful transfer audit. |

The included text data and logs contain personal details and plaintext credentials. The four files above are ignored by Git; keep them private and do not commit them. Passwords and PINs are stored and displayed as plaintext, and the login audit stores passwords. Use only disposable sample data. To start with clean files, create empty copies of all four data files in the application's working directory and add an operator record to `Users.txt` with permissions `-1`.

## Build and Run (Windows)

Requires a Windows console and a C++11-compatible compiler such as MinGW-w64 or Visual Studio. The program uses Windows console commands (`cls` and `pause>0`). Run it with its data files in the process working directory.

```powershell
g++ -std=c++11 main.cpp -o BankManagementSystem.exe
.\BankManagementSystem.exe
```

## Author

**Eng. Ahmed**  
GitHub: [ahmedjahmed24](https://github.com/ahmedjahmed24)