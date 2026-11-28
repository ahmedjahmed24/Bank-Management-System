#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
#include "clsUser.h"
using namespace std;

class clsManageUsersScreen : protected clsScreen
{
private:
    enum enManageUsersMenueOptions
    {
        eListUsers = 1,
        eAddNewUser = 2,
        eDeleteUser = 3,
        eUpdateUser = 4,
        eFindUser = 5,
        eMainMenue = 6
    };

    static short _ReadManageUsersMenueOption()
    {
        short Choice = 0;

        cout << "\n\tChoose What do you want to do From [1 To 6] ? ";
        Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\tError ! Enter a Number between [1 To 6] : ");

        return Choice;
    }

    static void _GoBackToManageUsersMenue()
    {
        cout << "\nPress any Key to go back to Manage Users Menue...";
        system("pause>0");

        ShowManageUsersScreen();
    }

    static void _ShowListUsersScreen()
    {
        // cout << "\n\tList Users Screen will be here\n";
        clsListUsersScreen::ShowUsersList();
    }

    static void _ShowAddNewUsersScreen()
    {
        // cout << "\n\tAdd New Users Screen will be here\n";
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }

    static void _ShowDeleteUsersScreen()
    {
        // cout << "\n\tDelete Users Screen will be here\n";
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowUpdateUsersScreen()
    {
        // cout << "\n\tUpdate Users Screen will be here\n";
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUsersScreen()
    {
        // cout << "\n\tFind Users Screen will be here\n";
        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {
        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListUsers:
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersMenue();
            break;

        case enManageUsersMenueOptions::eAddNewUser:
            system("cls");
            _ShowAddNewUsersScreen();
            _GoBackToManageUsersMenue();
            break;

        case enManageUsersMenueOptions::eDeleteUser:
            system("cls");
            _ShowDeleteUsersScreen();
            _GoBackToManageUsersMenue();
            break;

        case enManageUsersMenueOptions::eUpdateUser:
            system("cls");
            _ShowUpdateUsersScreen();
            _GoBackToManageUsersMenue();
            break;

        case enManageUsersMenueOptions::eFindUser:
            system("cls");
            _ShowFindUsersScreen();
            _GoBackToManageUsersMenue();
            break;

        case enManageUsersMenueOptions::eMainMenue:
            break;
        }
    }

public:
    static void ShowManageUsersScreen()
    {

        if (!CheckAccessRight(clsUser::enPermissions::pManageUsers))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("\t Manage Users Menue");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t Manage Users Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerformManageUsersMenueOption((enManageUsersMenueOptions)_ReadManageUsersMenueOption());
    }
};