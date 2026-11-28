#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsDeleteClientScreen : protected clsScreen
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

public:
        static void ShowDeleteClientScreen()
    {

        if (!CheckAccessRight(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }

        _DrawScreenHeader("\tDelete Client");

        cout << "\nEnter an Account Number : ";
        string AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number " << AccountNumber << " is Not Found ! Try another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClientInfo(Client);

        char Answer = 'n';
        cout << "\nAre you sure you want to delete this client ? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client.Delete())
            {
                cout << "\nClient Deleted Successfully :-)";
            }
            else
            {
                cout << "\nError, Client does Not Deleted !";
            }
        }
    }
};