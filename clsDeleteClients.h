#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using
namespace std; 
class clsDeleteClients :protected clsScreen
{
	static void PrintClient(clsBankClient& client) {
		cout << "First Name " << client.firstname << endl;
		cout << "Last  Name " << client.lastname << endl;

		cout << "Email      " << client.email << endl;

		cout << "Phone      " << client.phone << endl;

		cout << "AccountNumber  " << client.getaccountnumber()
			<< endl;
		cout << "Pincode        " << client.pincode << endl;
		cout << "AccountBalance " << client.accountBalance << endl;


	}
public:
	 static void DeleteClient() {
		 if (!checkacessright(clsUser::enPermissions::pDeleteClient)) {
			 return;

		 }
		 DrawScreenHeader(" Show Delete Client ");
		string accountnumber = "";
		cout << "Please Enter Account Number \n";
		accountnumber = clsInputValidate::ReadString();
		while (!(clsBankClient::IsClientExit
		(accountnumber))) {
			cout << "\n Account Number is not found,choose another one\n";

			accountnumber = clsInputValidate::ReadString();


		}
		clsBankClient client = clsBankClient::Find(accountnumber);

		char answer = 'n';
	PrintClient(client);
		cout << "  Delete client info\n";
		cout << "--------------------------\n";
		cout << "Do you want to delete that client\n [y] or [n]\n?";
		cin >> answer;

		if (answer == 'Y' || answer == 'y') {
			cout << "\n\nDelete Client :";
			cout << "\n____________________\n";


			if (client.Delete()) {
				cout << "deleted successfully\n";
				PrintClient(client);
			}
			else {
				cout << "Error clients wansn't deleted\n";
			}
		}

		else {
			cout << "Deleted cancelled \n";
		}
	}
};

