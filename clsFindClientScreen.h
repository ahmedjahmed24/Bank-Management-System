#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsFindClientScreen : protected clsScreen
{
private:
    static void _PrintClientInfo(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n-------------------";
        cout << "\nFirstName   :" << Client.GetFirstName();
        cout << "\nLastName    :" << Client.GetLastName();
        cout << "\nFullName    :" << Client.FullName();
        cout << "\nEmail       :" << Client.GetEmail();
        cout << "\nPhone       :" << Client.GetPhone();
        cout << "\nAcc. Number :" << Client.GetAccountNumber();
        cout << "\nPassword    :" << Client.GetPinCode();
        cout << "\nBalance     :" << Client.GetBalance();
        cout << "\n-------------------";
    }

public:
    static void ShowFindClientScreen()
    {

        if (!CheckAccessRight(clsUser::enPermissions::pFindClient))
        {
            return;
        }

        _DrawScreenHeader("\tFind Client");

        cout << "\nEnter an Account Number : ";
        string AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number " << AccountNumber << " is Not Found ! Try another one : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);

        if (!Client.IsEmpty())
        {
            cout << "\nClient Found :-)\n";
        }
        else
        {
            cout << "\nClient Was not Found :-(\n";
        }
        
        _PrintClientInfo(Client);
    }
};