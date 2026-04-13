#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
using namespace std;

class clsAddClient :protected clsScreen{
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
	static void AddNewClient() {
		if (!checkacessright(clsUser::enPermissions::pAddNewClient)) {
			return;

		}
		DrawScreenHeader("Add New Client ");
		string accountnumber = "";
		cout << "Please Enter Account Number \n";
		accountnumber = clsInputValidate::ReadString();
		while ((clsBankClient::IsClientExit
		(accountnumber))) {
			cout << "\n Account Number is  Exists,choose another one\n";

			accountnumber = clsInputValidate::ReadString();


		}
		clsBankClient NEWclient = clsBankClient::GetNewClient(accountnumber);
		cout << "  Update client info\n";
		cout << "--------------------------\n";
		Readclientinfo(NEWclient);
		cout << "--------------------------\n";

		clsBankClient::saveclientresult saveresult;

		saveresult = NEWclient.Save();
		switch (saveresult) {
		case clsBankClient::saveclientresult::ensceessedsave: {

			cout << "Client saved successfull\n";
			PrintClient(NEWclient);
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

};

