#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include"clsperson.h"
#include"clsString.h"
#include"clsDate.h"
#include"clsString.h"


using namespace std;

class clsBankClient : public clsperson
{
	enum enMode { Emptymode = 0, updatemode = 1, Addnewclient = 3 };

	enMode _Mode;
	string _AccountNumber;
	double _AccountBalance;
	string _Pincode;
	bool markfordelete = false;
	static clsBankClient _convertfromlinetoobject(string line) {
		vector<string>vstring = clsString::Split(line, "#//#");
		return clsBankClient(enMode::updatemode, vstring[0], vstring[1], vstring[2], vstring[3], vstring[4]
			, vstring[5], stod(vstring[6]));
	}
	static clsBankClient getemptyclientobject() {
		return clsBankClient(enMode::Emptymode, " ", "", "", "", "", "", 0);
	}

	static string _convertobjecttoline(clsBankClient& client, string seperator = "#//#") {
		string dataline = "";
		dataline += client.firstname + seperator;
		dataline += client.lastname + seperator;
		dataline += client.email + seperator;
		dataline += client.phone + seperator;
		dataline += client._AccountNumber + seperator;
		dataline += client._Pincode + seperator;
		dataline += to_string(client._AccountBalance);
		return dataline;

	}

	
	static void _saveclientdatatofile(vector<clsBankClient>& vclients) {
		fstream myfile;
		string line;
		myfile.open("clients", ios::out);
		if (myfile.is_open()) {
			for (clsBankClient& client : vclients) {
				if (client.markfordelete == false) {
					line = _convertobjecttoline(client);
					myfile << line << endl;
				}

			}
			myfile.close();

		}

	}

	void _adddatalinetofile(string line) {
		fstream myfile;
		myfile.open("clients", ios::out | ios::app);
		if (myfile.is_open()) {

			myfile << line << endl;
		}
		myfile.close();


	}
	void _AddNewClient() {

		_adddatalinetofile(_convertobjecttoline(*this));


	}
	string _Preparetransferlogregister(float amount, clsBankClient& Destinationclient, string username, string sperator = "#//#") {
		string dataline = "";
		dataline += clsDate::GetSystemDateTimeString() + sperator;
		dataline += getaccountnumber() + sperator;
		dataline += Destinationclient.getaccountnumber() + sperator;
		dataline += to_string(amount) + sperator;
		dataline += to_string(getaccountbalance()) + sperator;
		dataline += to_string(Destinationclient.accountBalance) + sperator;
		dataline += username ;

		return dataline;
}
		 void _RegisterTransferlog(float amount, clsBankClient& Destinationclient, string username) {
		 fstream myfile;
		 string dataline = _Preparetransferlogregister(amount, Destinationclient, username);
			
		 myfile.open("transferlogrecord", ios::out | ios::app);
		 if (myfile.is_open()) {
			 myfile << dataline;

		 }
		 myfile.close();

	}
	
public:
	struct stTransferlogRecord {
		string date;
		string srcAccountNumber;
		string desAccountNumber;
		float amount;
		float srccountbalance;
		float descountbalance;
		string UserName;

	};	
static	stTransferlogRecord _ConvertFromFileTransferRecord(string line) {
		stTransferlogRecord TransferlogRecord;
		vector <string>vTransferlogRecord = clsString::Split(line, "#//#");
		TransferlogRecord.date = vTransferlogRecord[0];
		TransferlogRecord.srcAccountNumber = vTransferlogRecord[1];
		TransferlogRecord.desAccountNumber = vTransferlogRecord[2];
		TransferlogRecord.amount = stof(vTransferlogRecord[3]);

		TransferlogRecord.srccountbalance = stof(vTransferlogRecord[4]);
		TransferlogRecord.descountbalance = stof(vTransferlogRecord[5]);
		TransferlogRecord.UserName = vTransferlogRecord[6];

		return TransferlogRecord;


	}clsBankClient(enMode mode, string firstname, string lastname, string email, string phone,
		string accountnumber, string pincode, double accountbalance) : clsperson(firstname, lastname, email, phone)
	{
		_Mode = mode;
		_AccountNumber = accountnumber;
		_AccountBalance = accountbalance;
		_Pincode = pincode;

	}
	void setAccountBalance(double accountbalance) {
		_AccountBalance = accountbalance;

	}
	double getaccountbalance() {
		return _AccountBalance;
	}
	void setpincode(string pincode) {
		_Pincode = pincode;

	}
	string getpincode() {
		return _Pincode;
	}

	string getaccountnumber() {
		return _AccountNumber;
	}

	bool isEmpty() {
		return (_Mode == enMode::Emptymode);
	}
	_declspec(property(get = getpincode, put = setpincode))string pincode;
	_declspec(property(get = getaccountbalance, put = setAccountBalance))double accountBalance;
	
	static vector<clsBankClient> _loaddatefromfiletoobject(string filename) {
		fstream myfile;
		vector<clsBankClient>vclients;
		string line;
		myfile.open(filename, ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsBankClient client = _convertfromlinetoobject(line);
				vclients.push_back(client);

			}
			myfile.close();
		}
		return vclients;
	}
	
	static vector<clsBankClient>Getlistclient() {
		return _loaddatefromfiletoobject("clients");
	}
	  void _Update() {
		vector<clsBankClient>vclients = _loaddatefromfiletoobject("clients");
		for (clsBankClient& client : vclients) {
			if (client._AccountNumber == getaccountnumber()) {
				client = *this;
				break;
			}

		}
		_saveclientdatatofile(vclients);
	}
		string contentfile = "clients";


	static clsBankClient Find(string accountnumber) {
		fstream myfile;
		string line;
		myfile.open("clients", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsBankClient client = _convertfromlinetoobject(line);
				if (client._AccountNumber == accountnumber) {
					myfile.close();
					return client;
				}
			}
			myfile.close();

		}
		return getemptyclientobject();
	}
	static clsBankClient Find(string accountnumber, string pincode) {
		fstream myfile;
		string line;
		myfile.open("clients", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsBankClient client = _convertfromlinetoobject(line);
				if (client._AccountNumber == accountnumber && client._Pincode == pincode) {
					myfile.close();
					return client;
				}

			}
			myfile.close();

		}
		return getemptyclientobject();
	}
	
	enum saveclientresult { enEmptysave = 1, ensceessedsave = 2, svFaildAccountNumberExists
	};
	saveclientresult Save() {
		switch (_Mode) {
		case enMode::Emptymode: {
			return saveclientresult::enEmptysave;
			break;
		}
		case enMode::updatemode: {
			_Update();
			return saveclientresult::ensceessedsave;
			break;
		}
		case enMode::Addnewclient: {
			if (clsBankClient::IsClientExit(_AccountNumber)) {
				return saveclientresult::svFaildAccountNumberExists;
				break;
			}
			else {
				_AddNewClient();
				return saveclientresult::ensceessedsave;
				break;
			}
		}
		}
	}
	static clsBankClient GetNewClient(string accountnumber) {
		return clsBankClient(Addnewclient, " ", "", "", "", accountnumber, "", 0);
	}
	bool Delete() {
		vector<clsBankClient>vclients = _loaddatefromfiletoobject("clients");
		for (clsBankClient& client : vclients) {
			if (client._AccountNumber == _AccountNumber) {
				client.markfordelete = true;
				break;

			}
		}
			_saveclientdatatofile(vclients);
			*this = getemptyclientobject();
			return true;
		}
	static bool IsClientExit(string accountnumber) {
		clsBankClient client = Find(accountnumber);
		return (!client.isEmpty());
	}
	 void Deposit(double Amount) {
		_AccountBalance+= Amount;
		Save();

	}
	 bool  withdrow(double Amount) {
		 {
			 if (_AccountBalance < Amount) {
				 return false;
			 }


			 else {


				 _AccountBalance -= Amount;
				 Save();
				 return true;
			 }
		 }
	 }
	 static double GetTotalBalances()
	 {
		 vector <clsBankClient> vClients = clsBankClient::Getlistclient();

		 double TotalBalances = 0;

		 for (clsBankClient Client : vClients)
		 {

			 TotalBalances += Client.accountBalance;
		 }

		 return TotalBalances;
	 }
	 bool Transfer(float amount, clsBankClient& Destinationclient,string username) {
		 if (amount > accountBalance) {
			 return false;
		 }
		 else {
			 withdrow(amount);
			 Destinationclient.Deposit(amount);
			 _RegisterTransferlog(amount, Destinationclient, username);
			 return true;


		 }
	 }

	static vector< stTransferlogRecord>GetTransferloginList() {
		 vector < stTransferlogRecord>vtransferrecordlist;
		 fstream myfile;
		 string line;
		 myfile.open("transferlogrecord", ios::in);
		 stTransferlogRecord transferrecord;
		 if (myfile.is_open()) {
			 while (getline(myfile, line)) {
				 transferrecord = _ConvertFromFileTransferRecord(line);
				 vtransferrecordlist.push_back(transferrecord);

			 }

		 }
		 myfile.close();
		 return vtransferrecordlist;
	 }
		


	};
