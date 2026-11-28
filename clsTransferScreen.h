#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsTransferScreen : protected clsScreen
{
private:
    static string _ReadAccountNumberToTransferFrom()
    {
        string AccountNumTransferFrom = "";

        cout << "\nPlease Enter Account Number to Transfer From : ";
        AccountNumTransferFrom = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumTransferFrom))
        {
            cout << "\nAccount Number [" << AccountNumTransferFrom << "] does Not Exist ! Try Another One : ";
            AccountNumTransferFrom = clsInputValidate::ReadString();
        }

        return AccountNumTransferFrom;
    }

    static string _ReadAccountNumberToTransferTo()
    {
        string AccountNumTransferTo = "";

        cout << "\nPlease Enter Account Number to Transfer To : ";
        AccountNumTransferTo = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumTransferTo))
        {
            cout << "\nAccount Number [" << AccountNumTransferTo << "] does Not Exist ! Try Another One : ";
            AccountNumTransferTo = clsInputValidate::ReadString();
        }

        return AccountNumTransferTo;
    }

    static void _PrintMiniInfoClient(clsBankClient Client)
    {
        cout << "\nClient Card:\n\n";
        cout << "____________________\n\n";
        cout << "Full Name  : " << Client.FullName() << endl;
        cout << "Acc.Number : " << Client.GetAccountNumber() << endl;
        cout << "Balance    : " << Client.GetBalance() << endl;
        cout << "\n____________________\n\n";
    }

    static double _ReadTransferAmount(clsBankClient &SourceClient)
    {
        double TransferAmount = 0;

        cout << "\nEnter Transfer Amount : ";
        TransferAmount = clsInputValidate::ReadDblNumber();

        while (TransferAmount > SourceClient.GetBalance() || TransferAmount <= 0)
        {
            cout << "Invalid Amount or Exceeds available Balance, Enter Another Amount : ";
            TransferAmount = clsInputValidate::ReadDblNumber();
        }

        return TransferAmount;
    }

public:
    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\t Transfer Screen");

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumberToTransferFrom());
        _PrintMiniInfoClient(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumberToTransferTo());
        _PrintMiniInfoClient(DestinationClient);

        double Amount = _ReadTransferAmount(SourceClient);

        char Answer = 'n';
        cout << "\nAre You sure you want to perform this operation? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.GetUserName()))
            {
                cout << "\nTransfer done successfully :-)\n";

                _PrintMiniInfoClient(SourceClient);
                _PrintMiniInfoClient(DestinationClient);
            }
            else
            {
                cout << "\nTransfer Failed :-(";
            }
        }
        else
        {
            cout << "\nOperation Was Cancelled .";
        }
    }
};