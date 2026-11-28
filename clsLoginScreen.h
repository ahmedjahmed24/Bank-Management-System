#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsGlobal.h"
#include "clsMainMenuScreen.h"
using namespace std;

class clsLoginScreen : protected clsScreen
{
private:
    static bool _Login()
    {
        bool LoginFailed = false;
        string UserName, Password;
        short LoginFailedCounter = 0;

        do
        {
            if (LoginFailed)
            {
                cout << "\nInvalid UserName/Password !\n\n";
                LoginFailedCounter++;

                cout << "You have " << 3 - LoginFailedCounter << " Trial(s) to Login";
            }

            if (LoginFailedCounter == 3)
            {
                cout << "\n\nYou are Locked to Login again :-(";
                return false;
            }

            cout << "\nEnter User Name : ";
            cin >> UserName;

            cout << "\nEnter Password : ";
            cin >> Password;

            CurrentUser = clsUser::Find(UserName, Password);

            LoginFailed = CurrentUser.IsEmpty();

        } while (LoginFailed);

        CurrentUser.AddToLoginFile();

        clsMainMenuScreen::ShowMainMenuScreen();

        return true;
    }

public:
    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");

        return _Login();
    }
};