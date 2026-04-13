#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsBankClient.h"
#include "clsUtil.h"

#include <iomanip>
using namespace std; 
class clsTotalbalances :protected clsScreen
{
private:

	 static void printTotalBalance(clsBankClient& client) {
		cout << "|" << left << setw(20) << client.getaccountnumber();
		cout << "|" << left << setw(20) << client.firstname;
		cout << "|" << left << setw(20) << client.accountBalance;
		cout << endl;


	}
public:
	  static void showTotalBalance() {
		 	double totalbalance = 0;
		vector<clsBankClient>vcleints = clsBankClient::_loaddatefromfiletoobject("Clients");
		 totalbalance = clsBankClient::GetTotalBalances();
		cout << "\t\t\t------------------------------------------------------------\n";
		cout << "\t\t\t                                Total Balance screen         \n";
		cout << "\t\t\t------------------------------------------------------------\n";
		cout << "|" << left << setw(20) << "Accountnumber";
		cout << "|" << left << setw(20) << "Client Name";
		cout << "|" << left << setw(20) << "Accountbalance ";
		cout << endl << endl;
		cout << "------------------------------------------------------------\n";

		cout << endl;
		if (vcleints.size() == 0) {
			cout << "Not clients found\n";
		}
		for (clsBankClient& client : vcleints) {
			printTotalBalance(client);

		}
		cout << "------------------------------------------------------------\n";
		cout << "\t\t\t" << totalbalance << endl; 
		cout << "\t\t" << clsUtil::NumberToText(int(totalbalance));

	}
	  
};

