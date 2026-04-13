#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using namespace std;
class clsWithdrowScreen : protected clsScreen
{
private:

    static void PrintClient(clsBankClient& client) {
        cout << "First Name  " << client.firstname << endl;
        cout << "Last  Name  " << client.lastname << endl;

        cout << "Email       " << client.email << endl;

        cout << "Phone       " << client.phone << endl;

        cout << "AccountNumber " << client.getaccountnumber()
            << endl;
        cout << "Pincode        " << client.pincode << endl;
        cout << "AccountBalance " << client.accountBalance << endl;


    }
    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber? ";
        cin >> AccountNumber;
        return AccountNumber;
    }



public:

    static void ShowWithdrow()
    {
        DrawScreenHeader("\t   Withdrow Screen");

        string AccountNumber = _ReadAccountNumber();


        while (!clsBankClient::IsClientExit(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        PrintClient(Client1);

        double Amount = 0;
        cout << "\nPlease enter withdrow amount? ";
        Amount = clsInputValidate::ReadDblNumber();

        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client1.withdrow(Amount)){
            cout << "\nAmount withdrow Successfully.\n";
            cout << "\nNew Balance Is: " << Client1.accountBalance;

        }
        else {
            cout << "\nCannot withdraw, Insuffecient Balance!\n";
            cout << "\nAmout to withdraw is: " << Amount;
            cout << "\nYour Balance is: " << Client1.accountBalance;

        }
    }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }

    }



};

