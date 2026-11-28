#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include "clsDate.h"
using namespace std;

class clsUser : public clsPerson
{
private:
    enum enMode
    {
        enEmptyMode = 1,
        enUpdateMode = 2,
        enAddNewMode = 3
    };

    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permessions;
    bool _MarkForDelete = false;

    static clsUser _ConvertUserLineToObject(string UserLine)
    {
        vector<string> vUsers = clsString::Split(UserLine, "#//#");

        return clsUser(enMode::enUpdateMode, vUsers[0], vUsers[1], vUsers[2], vUsers[3], vUsers[4], vUsers[5], stoi(vUsers[6]));
    }

    static string _ConvertUserObjectToLine(clsUser &User, string Separator = "#//#")
    {
        string UserLine = "";

        UserLine = UserLine + User.GetFirstName() + Separator;
        UserLine = UserLine + User.GetLastName() + Separator;
        UserLine = UserLine + User.GetEmail() + Separator;
        UserLine = UserLine + User.GetPhone() + Separator;
        UserLine = UserLine + User.GetUserName() + Separator;
        UserLine = UserLine + User.GetPassword() + Separator;
        UserLine = UserLine + to_string(User.GetPermessions());

        return UserLine;
    }

    static vector<clsUser> _LoadUsersInfoFromFile()
    {
        vector<clsUser> vUsers;

        fstream MyFile;
        MyFile.open("Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsUser User = _ConvertUserLineToObject(Line);
                vUsers.push_back(User);
            }

            MyFile.close();
        }

        return vUsers;
    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::enEmptyMode, "", "", "", "", "", "", 0);
    }

    void _SaveToFile(vector<clsUser> &vUsers)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsUser &User : vUsers)
            {
                DataLine = _ConvertUserObjectToLine(User);
                MyFile << DataLine << endl;
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsUser> vUsers = _LoadUsersInfoFromFile();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == GetUserName())
            {
                User = *this;
                break;
            }
        }

        _SaveToFile(vUsers);
    }

    void _AddUserLineToFile(string UserLine)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << UserLine << endl;
            MyFile.close();
        }
    }

    void _AddNew()
    {
        _AddUserLineToFile(_ConvertUserObjectToLine(*this));
    }

    void _SaveUsersDataToFile(vector<clsUser> &vUsers)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsUser &User : vUsers)
            {
                if (User._MarkForDelete == false)
                {
                    DataLine = _ConvertUserObjectToLine(User);
                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    string _PrepareLoginRecord(string Separator = "#//#")
    {
        string LoginRecord = "";

        LoginRecord = LoginRecord + clsDate::GetSystemDateAndTime() + Separator;
        LoginRecord = LoginRecord + _UserName + Separator;
        LoginRecord = LoginRecord + _Password + Separator;
        LoginRecord = LoginRecord + to_string(_Permessions);

        return LoginRecord;
    }

public:
    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permessions) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permessions = Permessions;
    }

    enum enPermissions
    {
        eAll = -1,
        pShowClientsList = 1,
        pAddNewClient = 2,
        pDeleteClient = 4,
        pUpdateClient = 8,
        pFindClient = 16,
        pTransactions = 32,
        pManageUsers = 64
    };

    struct stLoginRegisterInfo
    {
        string DateAndTime;
        string UserName;
        string Password;
        int Permissions;
    };

    void SetMode(enMode Mode)
    {
        _Mode = Mode;
    }

    enMode GetMode()
    {
        return _Mode;
    }

    void SetUserName(string UserName)
    {
        _UserName = UserName;
    }

    string GetUserName()
    {
        return _UserName;
    }

    void SetPassword(string Password)
    {
        _Password = Password;
    }

    string GetPassword()
    {
        return _Password;
    }

    void SetPermessions(int Permessions)
    {
        _Permessions = Permessions;
    }

    int GetPermessions()
    {
        return _Permessions;
    }

    string FullName()
    {
        return GetFirstName() + " " + GetLastName();
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::enEmptyMode);
    }

    static clsUser Find(string UserName)
    {
        vector<clsUser> vUsers = _LoadUsersInfoFromFile();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == UserName)
            {
                return User;
            }
        }
        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {
        vector<clsUser> vUsers = _LoadUsersInfoFromFile();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == UserName && User._Password == Password)
            {
                return User;
            }
        }

        return _GetEmptyUserObject();
    }

    static clsUser GetAddNewUserObject(string UserName)
    {
        return clsUser(enMode::enAddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector<clsUser> GetUsersList()
    {
        return _LoadUsersInfoFromFile();
    }

    enum enSaveResult
    {
        enFailedEmptyUser = 1,
        enFailedUserExist = 2,
        enSaveSucceeded = 3
    };

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::enEmptyMode:
            return enSaveResult::enFailedEmptyUser;

        case enMode::enUpdateMode:
            _Update();
            return enSaveResult::enSaveSucceeded;

        case enMode::enAddNewMode:
            if (IsUserExist(_UserName))
            {
                return enSaveResult::enFailedUserExist;
            }
            else
            {
                _AddNew();
                _Mode = enMode::enUpdateMode;
                return enSaveResult::enSaveSucceeded;
            }
        }

        return enSaveResult::enFailedEmptyUser;
    }

    static bool IsUserExist(string &UserName)
    {
        clsUser User = Find(UserName);

        return (!User.IsEmpty());
    }

    bool Delete()
    {
        vector<clsUser> vUsers = _LoadUsersInfoFromFile();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == GetUserName())
            {
                User._MarkForDelete = true;
                break;
            }
        }

        _SaveUsersDataToFile(vUsers);

        *this = _GetEmptyUserObject();

        return true;
    }

    bool CheckAccessPermission(enPermissions Permission)
    {
        if (this->_Permessions == enPermissions::eAll)
        {
            return true;
        }
        else if ((Permission & this->_Permessions) == Permission)
        {
            return true;
        }
        else
            return false;
    }

    void AddToLoginFile()
    {
        string LoginRecord = _PrepareLoginRecord();

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << LoginRecord << endl;
            MyFile.close();
        }
    }

    static stLoginRegisterInfo _ConvertLoginRegisterLineToRecord(std::string LoginRegisterLine)
    {
        std::vector<std::string> vLloginRegisters = clsString::Split(LoginRegisterLine, "#//#");

        stLoginRegisterInfo LoginRegisterRecord;

        LoginRegisterRecord.DateAndTime = vLloginRegisters[0];
        LoginRegisterRecord.UserName = vLloginRegisters[1];
        LoginRegisterRecord.Password = vLloginRegisters[2];
        LoginRegisterRecord.Permissions = std::stoi(vLloginRegisters[3]);

        return LoginRegisterRecord;
    }

    static vector<stLoginRegisterInfo> GetLoginRegistersList()
    {
        vector<stLoginRegisterInfo> vLoginRegisters;

        fstream MyFile;
        MyFile.open("LoginRegister.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            stLoginRegisterInfo LoginRegister;

            while (getline(MyFile, Line))
            {
                LoginRegister = _ConvertLoginRegisterLineToRecord(Line);

                vLoginRegisters.push_back(LoginRegister);
            }

            MyFile.close();
        }

        return vLoginRegisters;
    }
};