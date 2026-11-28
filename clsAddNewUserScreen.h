#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
using namespace std;

class clsAddNewUserScreen : protected clsScreen
{
private:
    static int _ReadPermissionsToSet()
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
        User.SetPermessions(_ReadPermissionsToSet());
    }

    static void _PrintUserInfo(clsUser &User)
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
    static void ShowAddNewUserScreen()
    {
        system("cls");

        string Title = "\t   Add New User";
        _DrawScreenHeader(Title);

        cout << "\nPlease Enter User Name : ";
        string UserName = clsInputValidate::ReadString();

        while (clsUser::IsUserExist(UserName))
        {
            cout << "\nUserName Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(NewUser);

        clsUser::enSaveResult SaveResult;
        SaveResult = NewUser.Save();

        switch (SaveResult)
        {
        case clsUser::enSaveResult::enFailedEmptyUser:
            cout << "\nSave Failed ! because the User is Empty :-(";
            break;

        case clsUser::enSaveResult::enFailedUserExist:
            cout << "\nSave Failed ! because the User Name is Already Exist :-(";
            break;

        case clsUser::enSaveResult::enSaveSucceeded:
            cout << "\nUser Added Successfully :-)";
            _PrintUserInfo(NewUser);
            break;
        }
    }
};