#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
using namespace std;

class clsUpdateUserScreen : protected clsScreen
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

    static int _ReadPermisssionsToSet()
    {
        int Permissions = 0;
        char Answer = 'n';

        cout << "\nDo you want to give full access ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n";

        cout << "\nShow Clients List ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pShowClientsList;
        }

        cout << "\nAdd New Client ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pUpdateClient;
        }

        cout << "\nFind Client ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pFindClient;
        }

        cout << "\n Transactions ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pTransactions;
        }

        cout << "\nManage Users ? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions = Permissions + clsUser::enPermissions::pManageUsers;
        }

        return Permissions;
    }

    static void _ReadUserInfo(clsUser &User)
    {
        cout << "\nEnter First Name : ";
        User.SetFirstName(clsInputValidate::ReadString());

        cout << "\nEnter Last Name : ";
        User.SetLastName(clsInputValidate::ReadString());

        cout << "\nEnter Email : ";
        User.SetEmail(clsInputValidate::ReadString());

        cout << "\nEnter Phone : ";
        User.SetPhone(clsInputValidate::ReadString());

        cout << "\nEnter Password : ";
        User.SetPassword(clsInputValidate::ReadString());

        cout << "\nEnter Permissions : ";
        User.SetPermessions(_ReadPermisssionsToSet());
    }

public:
    static void ShowUpdateUserScreen()
    {
        system("cls");

        _DrawScreenHeader("\tUpdate User Screen");

        cout << "\nPlease Enter a User Name : ";
        string UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUser Name [" << UserName << "] was Not Found ! Try another one : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::Find(UserName);
        _PrintUserInfo(User);

        char Answer = 'n';
        cout << "\nAre you sure you want to Update this User ? y/n ? ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n------------------------";
            cout << "\n\tUpdate User";
            cout << "\n------------------------";

            _ReadUserInfo(User);

            clsUser::enSaveResult SaveResult;
            SaveResult = User.Save();

            switch (SaveResult)
            {
            case clsUser::enSaveResult::enSaveSucceeded:
                cout << "\nUser Updated Successfully :-)";
                _PrintUserInfo(User);
                break;

            case clsUser::enSaveResult::enFailedEmptyUser:
                cout << "\nFailed Update ! because the user is Empty :-(";
                break;
            }
        }
        else
        {
            cout << "\nOperation was Cancelled .";
        }
    }
};