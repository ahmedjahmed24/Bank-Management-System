#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
using namespace std;

class clsListClientsScreen : protected clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClient &Client)
    {
        cout << setw(8) << left << "" << "| " << setw(15) << left << Client.GetAccountNumber();
        cout << "| " << setw(20) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.GetPhone();
        cout << "| " << setw(20) << left << Client.GetEmail();
        cout << "| " << setw(10) << left << Client.GetPinCode();
        cout << "| " << setw(12) << left << Client.GetBalance();
    }

public:
    static void ShowClientsList()
    {
        if (!CheckAccessRight(clsUser::enPermissions::pShowClientsList))
        {
            return;
        }

        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "\tClients List Screen";
        string SubTitle = "\t(" + to_string(vClients.size()) + ") Client(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << setw(8) << left << "" << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(12) << "Balance";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        if (vClients.size() == 0)
        {
            cout << "\nNo clients Available in the System !";
        }
        else
        {
            for (clsBankClient &C : vClients)
            {
                _PrintClientRecordLine(C);
                cout << endl;
            }

            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "_________________________________________\n"
                 << endl;
        }
    }
};