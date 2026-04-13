#pragma once
#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
class clsTransfer :  protected clsScreen
{
private:

    static void PrintClient(clsBankClient& client) {
        cout << "Client Card \n";
        cout << "__________________________________________\n";
        cout << "FULL Name :    " << client.FullName() << endl;



        cout << "AccountNumber  :" << client.getaccountnumber() << endl;
        cout << "AccountBalance :" << client.accountBalance << endl;

        cout << "__________________________________________\n";

    }
    static string _ReadAccountNumber(string message)
    {
        string AccountNumber = "";
        cout << message;
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExit(AccountNumber)) {
            cout << "client number is not found ,please enter another one \n";
            AccountNumber = clsInputValidate::ReadString();

        }
        return AccountNumber;
    }

    static float ReadAmount(clsBankClient sourceclient) {
        cout << "\n Enter Amount  \n";
        float amount =  clsInputValidate::ReadFloatNumber();
        while (amount > sourceclient.accountBalance) {
            cout << "Amount EXceeds the available Balance, please enter amount\n";
             amount = clsInputValidate::ReadFloatNumber();

        }

        return amount;
}

public:

    static void ShowTransferScreen()
    {
        DrawScreenHeader("\t Transfer  Screen");
        vector<clsBankClient>vclient = clsBankClient::Getlistclient();
        string accountnumber = _ReadAccountNumber("\nPlease enter AccountNumber Transfer From ? ");
        
        clsBankClient sourceclient = clsBankClient::Find(accountnumber);
        PrintClient(sourceclient);
        cout << endl;
         accountnumber = _ReadAccountNumber("\nPlease enter AccountNumber Transfer to ? ");

        clsBankClient Destinationclient = clsBankClient::Find(accountnumber);
        PrintClient(Destinationclient);
        float amount = ReadAmount(sourceclient);
        char answer = 'y';
        cout<<"Are you sure Transfer this Operation [Y]or[N]\n";
        cin >> answer;

        if (answer == 'y' || answer == 'Y') {

            if (sourceclient.Transfer(amount, Destinationclient,CurrentUser.username)) {
                cout << "Transferd done successfully \n";

            }
            else {
                cout << "Transferd Failed\n";
            }
        
            }
            PrintClient(sourceclient);      
            PrintClient(Destinationclient);

    }





};

