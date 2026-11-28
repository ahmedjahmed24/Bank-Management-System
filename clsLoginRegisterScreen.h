#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void _PrintLoginRegisterRecord(clsUser::stLoginRegisterInfo LoginRegister)
    {
        cout << setw(8) << left << "" << "| " << setw(25) << left << LoginRegister.DateAndTime;
        cout << "| " << setw(20) << left << LoginRegister.UserName;
        cout << "| " << setw(15) << left << LoginRegister.Password;
        cout << "| " << setw(12) << left << LoginRegister.Permissions;
    }

public:
    static void ShowLoginRegisterScreen()
    {
        vector<clsUser::stLoginRegisterInfo> vLoginRegisters = clsUser::GetLoginRegistersList();

        string Title = "\tLogin Register List Screen";
        string SubTitle = "\t\t(" + to_string(vLoginRegisters.size()) + ") Record(s)";
        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;
        cout << setw(8) << left << "" << "| " << left << setw(25) << "Date/Time";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(15) << "Password";
        cout << "| " << left << setw(12) << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n"
             << endl;

        if (vLoginRegisters.size() == 0)
        {
            cout << "\nNo Login Registers Available in The System !";
        }
        else
        {
            for (clsUser::stLoginRegisterInfo &LoginRegister : vLoginRegisters)
            {
                _PrintLoginRegisterRecord(LoginRegister);
                cout << endl;
            }

            cout << setw(8) << left << "" << "\n\t_______________________________________________________";
            cout << "_________________________________________\n"
                 << endl;
        }
    }
};