#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListClientsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsGlobal.h"
using namespace std;

class clsMainMenuScreen : protected clsScreen
{
private:
    enum enMainMenuOptions
    {
        eListClients = 1,
        eAddNewClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eTransactions = 6,
        eManageUsers = 7,
        eLoginRegister = 8,
        eLogout = 9
    };

    static short _ReadMainMenuOption()
    {
        short Choice = 0;

        cout << "\n\tChoose what do you want to do from [1 To 9] ? ";
        Choice = clsInputValidate::ReadShortNumberBetween(1, 9, "\tError, Enter a number between 1->9 : ");

        return Choice;
    }

    static void _ShowListClientsScreen()
    {
        // cout << "\nlist clients screen will be here\n";

        clsListClientsScreen::ShowClientsList();
    }

    static void _ShowDeleteClientsScreen()
    {
        // cout << "\ndelete clients screen will be here\n";
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowTransactionsScreen()
    {
        // cout << "\ntransactions screen will be here\n";
        clsTransactionsScreen::ShowTransactionsScreen();
    }

    static void _ShowAddNewClientsScreen()
    {
        // cout << "\nadd new client screen will be here\n";
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowFindClientsScreen()
    {
        // cout << "\nFind client screen will be here\n";
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowUpdateClientsScreen()
    {
        // cout << "\nupdate client screen will be here\n";
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowManageUsersScreen()
    {
        // cout << "\nmanage users screen will be here\n";
        clsManageUsersScreen::ShowManageUsersScreen();
    }

    static void _ShowLoginRegisterScreen()
    {
        // cout << "\nlogin register screen will be here\n";
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _Logout()
    {
        // cout << "\nLogout screen will be here\n";
        CurrentUser = clsUser::Find("", "");

        // clsLoginScreen::ShowLoginScreen();
    }

    static void _GoBackToMainMenu()
    {
        cout << "\npress any key to go back to Main Menu...\n";
        system("pause>0");

        ShowMainMenuScreen();
    }

    static void _PerformMainMenuOption(enMainMenuOptions MainMenuOption)
    {
        switch (MainMenuOption)
        {
        case enMainMenuOptions::eListClients:
            system("cls");
            _ShowListClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eFindClient:
            system("cls");
            _ShowFindClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eTransactions:
            system("cls");
            _ShowTransactionsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eManageUsers:
            system("cls");
            _ShowManageUsersScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eLoginRegister:
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenuOptions::eLogout:
            system("cls");
            _Logout();
            // _GoBackToMainMenu();
            break;
        }
    }

public:
    static void ShowMainMenuScreen()
    {
        cout << endl;
        _DrawScreenHeader("\t    Main Screen\n");

        cout << "\n\t\t\t\t==========================================================\n";
        cout << "\t\t\t\t\t\t\tMain Menu\t\t\t\t";
        cout << "\n\t\t\t\t==========================================================\n";
        cout << "\t\t\t\t[1] Show Client List.\n";
        cout << "\t\t\t\t[2] Add New Client.\n";
        cout << "\t\t\t\t[3] Delete Client.\n";
        cout << "\t\t\t\t[4] Update Client Info.\n";
        cout << "\t\t\t\t[5] Find Client.\n";
        cout << "\t\t\t\t[6] Transactions.\n";
        cout << "\t\t\t\t[7] Manage Users.\n";
        cout << "\t\t\t\t[8] Login Register Screen.\n";
        cout << "\t\t\t\t[9] Logout.\n";
        cout << "\t\t\t\t==========================================================\n";

        _PerformMainMenuOption(enMainMenuOptions(_ReadMainMenuOption()));
    }
};