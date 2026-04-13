#pragma once
#include <iostream>
#include <vector>

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using namespace std;
class clsShowClientList: protected clsScreen
{
    static void PrintClientRecordLine(clsBankClient Client)
    {

        cout << "| " << setw(15) << left << Client.getaccountnumber();
        cout << "| " << setw(10) << left << Client.getpincode();
        cout << "| " << setw(40) << left << Client.firstname;
        cout << "| " << setw(12) << left << Client.phone;
        cout << "| " << setw(12) << left << Client.getaccountbalance();

    }
public:
	 static void ShowAllClientsScreen() {
         if (!checkacessright(clsUser::enPermissions::pListClients)) {
             return;

         }
        
            vector < clsBankClient > vClients = clsBankClient::Getlistclient();

            string title= "\t\tMain Client List\n";
            string subtitle = "\tClient List ( "+ to_string(vClients.size())+"  ) Client(s).";

            DrawScreenHeader(title, subtitle);


            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            cout << "| " << left << setw(15) << "Accout Number";
            cout << "| " << left << setw(10) << "Pin Code";
            cout << "| " << left << setw(40) << "Client Name";
            cout << "| " << left << setw(12) << "Phone";
            cout << "| " << left << setw(12) << "Balance";
            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

            if (vClients.size() == 0)
                cout << "\t\t\t\tNo Clients Available In the System!";
            else

                for (clsBankClient Client : vClients)
                {
                 PrintClientRecordLine(Client);
                    cout << endl;
                }

            cout << "\n_______________________________________________________";
            cout << "_________________________________________\n" << endl;

        }


	

};

