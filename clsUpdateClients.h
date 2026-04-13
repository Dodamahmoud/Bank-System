#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using namespace std;
class clsUpdateClients:protected clsScreen
{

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
	static void  Readclientinfo(clsBankClient& client) {
		cout << "Enter First Name \n";
		client.firstname = clsInputValidate::ReadString();
		cout << "Enter Last Name \n";
		client.lastname = clsInputValidate::ReadString();
		cout << "Enter Email \n";
		client.email = clsInputValidate::ReadString();
		cout << "Enter Phone \n";
		client.phone = clsInputValidate::ReadString();
		cout << "Enter Pin Code \n";
		client.pincode = clsInputValidate::ReadString();
		cout << "Enter Account Balance \n";
		client.accountBalance = clsInputValidate::ReadFloatNumber();

	}
public:
	static void UpdateClients() {
		if (!checkacessright(clsUser::enPermissions::pUpdateClients)) {
			return;

		}
		DrawScreenHeader(" Show Update Client ");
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
		cout << "--------------------------\n";
		cout << "Do you want to Update that client\n [y] or [n]\n?";
		cin >> answer;
		if (answer == 'Y' || answer == 'y') {

			cout << "\n\nUpdate Client Info:";
			cout << "\n____________________\n";

			Readclientinfo(client);


			clsBankClient::saveclientresult saveresult;

			saveresult = client.Save();
			switch (saveresult) {
			case clsBankClient::saveclientresult::ensceessedsave: {
				PrintClient(client);

				cout << "\nClient saved successfull\n";
				break;
			}
			case clsBankClient::saveclientresult::enEmptysave: {
				cout << "Error, account wasn't save because it is empty \n";
				break;
			}
			case clsBankClient::saveclientresult::svFaildAccountNumberExists:
			{
				cout << "\nError account was not saved because account number is used!\n";
				break;

			}
			}

		}
	}
		
};

