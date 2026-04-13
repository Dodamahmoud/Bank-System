#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include <iomanip>
using namespace std; 
class clsFindClients:protected clsScreen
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
	static void FindClient() {
		if (!checkacessright(clsUser::enPermissions::pFindClient)) {
			return;

		}
		DrawScreenHeader("Find Client ");
		string accountnumber = "";
		cout << "Please Enter Account Number \n";
		accountnumber = clsInputValidate::ReadString();
		while (!(clsBankClient::IsClientExit(accountnumber))) {
			cout << "\n Account Number is  Exists,choose another one\n";

			accountnumber = clsInputValidate::ReadString();


		}
		clsBankClient client = clsBankClient::Find(accountnumber);
		if (client.isEmpty()) {
			cout << "\nClient Not Found \n";
		}
		else {
			cout << "\nClient Found \n";

		}

		PrintClient(client);
	}

};

