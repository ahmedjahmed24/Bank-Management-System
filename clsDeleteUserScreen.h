#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
private:
    static void _PrintUserInfo(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.GetFirstName();
        cout << "\nLastName    : " << User.GetLastName();
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.GetEmail();
        cout << "\nPhone       : " << User.GetPhone();
        cout << "\nUser Name   : " << User.GetUserName();
        cout << "\nPassword    : " << User.GetPassword();
        cout << "\nPermissions : " << User.GetPermessions();
        cout << "\n___________________\n";
    }

public:
    static void ShowDeleteUserScreen()
    {
        system("cls");

        string UserName = "";

        _DrawScreenHeader("\tDelete User Screen");

        cout << "\nPlease Enter a User Name : ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser Name [" << UserName << "] is Not Found ! Try another one : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _PrintUserInfo(User);

        char Answer = 'n';
        cout << "\nAre you sure you want to Delete this User ? y/n ? ";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            if (User.Delete())
            {
                cout << "\nUser Deleted Successfully :-)";
                _PrintUserInfo(User);
            }
            else
            {
                cout << "\nError! User Was Not Deleted .";
            }
        }
        else
        {
            cout << "\nOperation Was Cancelled .";
        }
    }
};