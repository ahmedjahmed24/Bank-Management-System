#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsUpdateClientScreen : protected clsScreen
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
    static void ShowUpdateClientScreen()
    {

        if (!CheckAccessRight(clsUser::enPermissions::pUpdateClient))
        {
            return;
        }

        _DrawScreenHeader("\tUpdate Client");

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
        cout << "\nAre you sure you want to update this client ? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n\t\t-------------------------------\n";
            cout << "\t\t\t Update Client ";
            cout << "\n\t\t-------------------------------\n";

            _ReadClientInfo(Client);

            clsBankClient::enSaveResults SaveResult;
            SaveResult = Client.Save();

            switch (SaveResult)
            {
            case clsBankClient::enSaveResults::enSaveFailedEmptyClient:
                cout << "\nUpdate Client Failed because the client is empty :-(";
                break;

            case clsBankClient::enSaveResults::enSaveSucceeded:
                cout << "\nClient Updated Successfully :-)";
                _PrintClientInfo(Client);
                break;
            }
        }
    }
};