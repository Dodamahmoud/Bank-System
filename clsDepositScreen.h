#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using namespace std; 
class clsDepositScreen : protected clsScreen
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

    static void ShowDeposit()
    {
        DrawScreenHeader("\t   Deposit Screen");

        string AccountNumber = _ReadAccountNumber();


        while (!clsBankClient::IsClientExit(AccountNumber))
        {
            cout << "\nClient with [" << AccountNumber << "] does not exist.\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        PrintClient(Client1);

        double Amount = 0;
        cout << "\nPlease enter deposit amount? ";
        Amount = clsInputValidate::ReadDblNumber();

        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            Client1.Deposit(Amount);
            cout << "\nAmount Deposited Successfully.\n";
            cout << "\nNew Balance Is: " << Client1.accountBalance;

        }
        else
        {
            cout << "\nOperation was cancelled.\n";
        }

    }



};

