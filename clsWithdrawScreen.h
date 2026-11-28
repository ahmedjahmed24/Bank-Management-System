#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsWithdrawScreen : protected clsScreen
{
private:
    static string _ReadAccountNumber()
    {
        string AccountNumber = "";

        cout << "\nPlease Enter an account number : ";
        AccountNumber = clsInputValidate::ReadString();

        return AccountNumber;
    }

    static void _PrintClientInfo(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n-------------------";
        cout << "\nFirstName   :" << Client.GetFirstName();
        cout << "\nLastName    :" << Client.GetLastName();
        cout << "\nFullName    :" << Client.FullName();
        cout << "\nEmail       :" << Client.GetEmail();
        cout << "\nPhone       :" << Client.GetPhone();
        cout << "\nAcc. Number :" << Client.GetAccountNumber();
        cout << "\nPassword    :" << Client.GetPinCode();
        cout << "\nBalance     :" << Client.GetBalance();
        cout << "\n-------------------";
    }

public:
    static void ShowWithdrawScreen()
    {
        system("cls");

        _DrawScreenHeader("\t   Withdraw Screen");

        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does Not Exist ! Try another one : ";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        double WithdrawAmount = 0;
        cout << "\nPlease Enter Withdraw Amount : ";
        WithdrawAmount = clsInputValidate::ReadDblNumber();

        if (WithdrawAmount > Client.GetBalance())
        {
            cout << "\nCannot withdraw, Insufficient Balance!\n";
            cout << "\nAmount to withdraw is: " << WithdrawAmount;
            cout << "\nYour Balance is: " << Client.GetBalance();
        }
        else
        {
            char Answer = 'n';

            cout << "\nAre you sure you want to perform this transaction ? y/n ? ";
            cin >> Answer;

            if (Answer == 'y' || Answer == 'Y')
            {
                Client.Withdraw(WithdrawAmount);

                cout << "\nAmount Withdrew Successfully :-)";
                cout << "\nNew Balance is : " << Client.GetBalance();
            }
            else
            {
                cout << "\nOperation was cancelled.\n";
            }
        }
    }
};