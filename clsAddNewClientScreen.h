#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _PrintClientInfo(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n-------------------";
        cout << "\nFirstName :" << Client.GetFirstName();
        cout << "\nLastName :" << Client.GetLastName();
        cout << "\nFullName :" << Client.FullName();
        cout << "\nEmail :" << Client.GetEmail();
        cout << "\nPhone :" << Client.GetPhone();
        cout << "\nAcc. Number :" << Client.GetAccountNumber();
        cout << "\nPassword :" << Client.GetPinCode();
        cout << "\nBalance :" << Client.GetBalance();
        cout << "\n-------------------";
    }

    static void _ReadClientInfo(clsBankClient &Client)
    {
        cout << "\nEnter First Name : ";
        Client.SetFirstName(clsInputValidate::ReadString());

        cout << "\nEnter Last Name : ";
        Client.SetLastName(clsInputValidate::ReadString());

        cout << "\nEnter Pin Code : ";
        Client.SetPinCode(clsInputValidate::ReadString());

        cout << "\nEnter Email : ";
        Client.SetEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone : ";
        Client.SetPhone(clsInputValidate::ReadString());

        cout << "\nEnter Balance : ";
        Client.SetBalance(clsInputValidate::ReadDblNumber());
    }

public:

    static void ShowAddNewClientScreen()
    {

        if (!CheckAccessRight(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }

        _DrawScreenHeader("\tAdd New Client");

        cout << "\nEnter an account number : ";
        string AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount number is already exist ! Try Another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;
        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClient::enSaveResults::enSaveFailedEmptyClient:
            cout << "\nFailed Add Client because client is empty :-(";
            break;

        case clsBankClient::enSaveResults::enSaveFailedAccountNumberExist:
            cout << "\nFailed Add Client because Account number is already exist :-(";
            break;

        case clsBankClient::enSaveResults::enSaveSucceeded:
            cout << "\nClient Added successfully :-)";
            _PrintClientInfo(NewClient);
            break;
        }
    }
};