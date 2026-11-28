#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsDepositScreen : protected clsScreen
{
private:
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

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber? ";
        AccountNumber = clsInputValidate::ReadString();
        return AccountNumber;
    }

public:
    static void ShowDepositScreen()
    {
        system("cls");

        _DrawScreenHeader("\t  Deposit Screen");

        string AccountNumber = _ReadAccountNumber();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nClient With [" << AccountNumber << "] Account Number was Not Found ! Try Again :";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        double DepositAmount = 0;
        cout << "\nPlease Enter Deposit Amount : ";
        DepositAmount = clsInputValidate::ReadDblNumber();

        char Answer = 'n';
        cout << "\nAre you sure you want to perform this transaction ? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            Client.Deposit(DepositAmount);

            cout << "\nAmount Deposited successfully :-)";
            cout << "\nNew Balance is : " << Client.GetBalance();
        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }
    }
};