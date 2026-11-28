#pragma warning(disable : 4996)
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "clsPerson.h"
#include "clsString.h"
#include "clsGlobal.h"
using namespace std;

class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        enEmptyMode = 0,
        enUpdateMode = 1,
        enAddNewMode = 2
    };

    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _Balance;
    bool _MarkForDelete = false;

    static clsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#")
    {
        vector<string> vClients = clsString::Split(Line, Separator);

        return clsBankClient(enMode::enUpdateMode, vClients[0], vClients[1], vClients[2], vClients[3], vClients[4], vClients[5], stof(vClients[6]));
    }

    static clsBankClient _GetEmptyClient()
    {
        return clsBankClient(enMode::enEmptyMode, "", "", "", "", "", "", 0);
    }

    static vector<clsBankClient> _LoadClientsInfoFromFile()
    {
        vector<clsBankClient> vClients;

        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);

                vClients.push_back(Client);
            }

            MyFile.close();
        }

        return vClients;
    }

    string _ConvertClientObjectToLine(clsBankClient &Client, string Separator = "#//#")
    {
        string ClientLine = "";

        ClientLine = ClientLine + Client.GetFirstName() + Separator;
        ClientLine = ClientLine + Client.GetLastName() + Separator;
        ClientLine = ClientLine + Client.GetEmail() + Separator;
        ClientLine = ClientLine + Client.GetPhone() + Separator;
        ClientLine = ClientLine + Client.GetAccountNumber() + Separator;
        ClientLine = ClientLine + Client.GetPinCode() + Separator;
        ClientLine = ClientLine + to_string(Client.GetBalance());

        return ClientLine;
    }

    void _SaveToFile(vector<clsBankClient> &vClients)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsBankClient &C : vClients)
            {
                DataLine = _ConvertClientObjectToLine(C);
                MyFile << DataLine << endl;
            }

            MyFile.close();
        }
    }

    void _Update()
    {
        vector<clsBankClient> vClients = _LoadClientsInfoFromFile();

        for (clsBankClient &C : vClients)
        {
            if (C._AccountNumber == GetAccountNumber())
            {
                C = *this;
                break;
            }
        }

        _SaveToFile(vClients);
    }

    void _AddClientLineToFile(string ClientLine)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << ClientLine << endl;
            MyFile.close();
        }
    }

    void _AddNew()
    {
        _AddClientLineToFile(_ConvertClientObjectToLine(*this));
    }

    void _SaveClientsDataToFile(vector<clsBankClient> &vClients)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);

        string DataLine;
        if (MyFile.is_open())
        {
            for (clsBankClient &C : vClients)
            {
                if (C._MarkForDelete == false)
                {
                    DataLine = _ConvertClientObjectToLine(C);

                    MyFile << DataLine << endl;
                }
            }

            MyFile.close();
        }
    }

    string _PrepareTransferLogLine(clsBankClient &DestinationClient, double Amount, string UserName, string Separator = "#//#")
    {
        string TransferLogLine = "";

        TransferLogLine = TransferLogLine + _AccountNumber + Separator;
        TransferLogLine = TransferLogLine + DestinationClient.GetAccountNumber() + Separator;
        TransferLogLine = TransferLogLine + to_string(Amount) + Separator;
        TransferLogLine = TransferLogLine + to_string(_Balance) + Separator;
        TransferLogLine = TransferLogLine + to_string(DestinationClient.GetBalance()) + Separator;
        TransferLogLine = TransferLogLine + clsDate::GetSystemDateAndTime() + Separator;
        TransferLogLine = TransferLogLine + UserName;

        return TransferLogLine;
    }

    void _RegisterTransferLog(clsBankClient &DestinationClient, double &Amount, string UserName)
    {
        string TransferRegisterLine = _PrepareTransferLogLine(DestinationClient, Amount, UserName);

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << TransferRegisterLine << endl;
            MyFile.close();
        }
    }

public:
    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float Balance) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _Balance = Balance;
    }

    struct stTransferLogInfo
    {
        string DateAndTime;
        string AccountNumber1;
        string AccountNumber2;
        double Amount;
        double Balance1;
        double Balance2;
        string UserName;
    };

    string GetAccountNumber()
    {
        return _AccountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }

    void SetMode(enMode Mode)
    {
        _Mode = Mode;
    }

    enMode GetMode()
    {
        return _Mode;
    }

    void SetBalance(float Balance)
    {
        _Balance = Balance;
    }

    float GetBalance()
    {
        return _Balance;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::enEmptyMode);
    }

    static clsBankClient Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);

                if (Client._AccountNumber == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();
        }

        return _GetEmptyClient();
    }

    static clsBankClient Find(string AccountNumber, string Pincode)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line);

                if (Client._AccountNumber == AccountNumber && Client._PinCode == Pincode)
                {
                    MyFile.close();
                    return Client;
                }
            }

            MyFile.close();
        }

        return _GetEmptyClient();
    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client = Find(AccountNumber);

        return (!Client.IsEmpty());
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::enAddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    enum enSaveResults
    {
        enSaveFailedEmptyClient = 0,
        enSaveSucceeded = 1,
        enSaveFailedAccountNumberExist = 2
    };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::enEmptyMode:
            return enSaveResults::enSaveFailedEmptyClient;

        case enMode::enUpdateMode:
            _Update();
            return enSaveResults::enSaveSucceeded;

        case enMode::enAddNewMode:
            if (IsClientExist(_AccountNumber))
            {
                return enSaveResults::enSaveFailedAccountNumberExist;
            }
            else
            {
                _AddNew();
                _Mode = enMode::enUpdateMode;
                return enSaveResults::enSaveSucceeded;
            }
        }

        return enSaveResults::enSaveFailedEmptyClient;
    }

    static vector<clsBankClient> GetClientsList()
    {
        return _LoadClientsInfoFromFile();
    }

    bool Delete()
    {
        vector<clsBankClient> vClients = _LoadClientsInfoFromFile();

        for (clsBankClient &C : vClients)
        {
            if (C._AccountNumber == GetAccountNumber())
            {
                C._MarkForDelete = true;
                break;
            }
        }

        _SaveClientsDataToFile(vClients);

        *this = _GetEmptyClient();

        return true;
    }

    void Deposit(double Amount)
    {
        _Balance = _Balance + Amount;

        Save();
    }

    bool Withdraw(double Amount)
    {
        if (Amount > _Balance)
        {
            return false;
        }
        else
        {
            _Balance = _Balance - Amount;

            Save();
        }

        return true;
    }

    static double GetTotalBalances()
    {
        vector<clsBankClient> vClients = _LoadClientsInfoFromFile();

        double TotalBalances = 0;

        for (clsBankClient &C : vClients)
        {
            TotalBalances = TotalBalances + C._Balance;
        }

        return TotalBalances;
    }

    bool Transfer(double Amount, clsBankClient &DestinationClient, string UserName)
    {
        if (Amount > _Balance || Amount <= 0)
        {
            return false;
        }

        Withdraw(Amount);
        DestinationClient.Deposit(Amount);

        _RegisterTransferLog(DestinationClient, Amount, UserName);

        return true;
    }

    static stTransferLogInfo _ConvertTransferLogLineToRecord(string Line, string Separator = "#//#")
    {
        stTransferLogInfo TransferLogRecord;
        vector<string> vTransferLog = clsString::Split(Line, Separator);

        TransferLogRecord.AccountNumber1 = vTransferLog[0];
        TransferLogRecord.AccountNumber2 = vTransferLog[1];
        TransferLogRecord.Amount = stod(vTransferLog[2]);
        TransferLogRecord.Balance1 = stod(vTransferLog[3]);
        TransferLogRecord.Balance2 = stod(vTransferLog[4]);
        TransferLogRecord.DateAndTime = vTransferLog[5];
        TransferLogRecord.UserName = vTransferLog[6];

        return TransferLogRecord;
    }

    static vector<stTransferLogInfo> GetTransferLoginRegistersList()
    {
        vector<stTransferLogInfo> vTransferLog;

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            stTransferLogInfo TransferLog;

            while (getline(MyFile, Line))
            {
                TransferLog = _ConvertTransferLogLineToRecord(Line);

                vTransferLog.push_back(TransferLog);
            }

            MyFile.close();
        }

        return vTransferLog;
    }
};