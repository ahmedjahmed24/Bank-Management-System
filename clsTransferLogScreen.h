#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsGlobal.h"
using namespace std;

class clsTransferLogScreen : protected clsScreen
{
private:
    static void _PrintTransferLogRecord(clsBankClient::stTransferLogInfo Record)
    {
        cout << setw(8) << left << "" << "| " << setw(23) << left << Record.DateAndTime;
        cout << "| " << setw(8) << left << Record.AccountNumber1;
        cout << "| " << setw(8) << left << Record.AccountNumber2;
        cout << "| " << setw(8) << left << Record.Amount;
        cout << "| " << setw(10) << left << Record.Balance1;
        cout << "| " << setw(10) << left << Record.Balance2;
        cout << "| " << setw(8) << left << Record.UserName;
    }

public:
    static void ShowTransferLogScreen()
    {
        vector<clsBankClient::stTransferLogInfo> vTransferRegisters = clsBankClient::GetTransferLoginRegistersList();

        string Title = "\t Transfer Log List Screen";
        string SubTitle = "\t  (" + to_string(vTransferRegisters.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        if (vTransferRegisters.size() == 0)
        {
            cout << "\nNo Transfers Available in The System !";
        }
        else
        {
            for (clsBankClient::stTransferLogInfo &Record : vTransferRegisters)
            {
                _PrintTransferLogRecord(Record);
                cout << endl;
            }

            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "_________________________________________\n"
                 << endl;
        }
    }
};