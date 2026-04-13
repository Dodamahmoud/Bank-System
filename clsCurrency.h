#pragma once
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include"clsperson.h"
#include"clsString.h"
#include"clsDate.h"


class clsCurrency
{
	enum enMode { Emptymode = 0, updatemode = 1};
public:
	enMode _Mode;
	string Country;
	string CurrenyCode;
	string CurrenyName;
	float Rate ;

	static clsCurrency _convertfromlinetoobject(string line) {
		vector<string>vstring = clsString::Split(line, "#//#");
		return clsCurrency(enMode::updatemode, vstring[0], vstring[1], vstring[2], stof(vstring[3]));
			
	}
	
	

	static string _convertobjecttoline(clsCurrency& currency, string seperator = "#//#") {
		string dataline = "";
		dataline += currency.Country + seperator;
		dataline += currency.CurrenyCode + seperator;
		dataline += currency.CurrenyName + seperator;
		dataline += to_string(currency.Rate) ;
		
		return dataline;

	}


	static void _saveclientdatatofile(vector<clsCurrency>& vcurrency) {
		fstream myfile;
		string line;
		myfile.open("Currencies", ios::out );
		if (myfile.is_open()) {
			for (clsCurrency& currency : vcurrency) {
					line = _convertobjecttoline(currency);
					myfile << line << endl;
				}

			}
			myfile.close();

		

	}

	void _adddatalinetofile(string line) {
		fstream myfile;
		myfile.open("Currencies", ios::out | ios::app);
		if (myfile.is_open()) {

			myfile << line << endl;
		}
		myfile.close();


	}
	void _AddNewcurrency() {

		_adddatalinetofile(_convertobjecttoline(*this));


	}
	
public:
	clsCurrency(enMode mode, string country, string Currenycode, string Currenyname, float rate)
			{
		_Mode = mode;
		Country = country;
		CurrenyCode = Currenycode;
		CurrenyName = Currenyname;
		Rate = rate;

	}
	

	string getcountry() {
		return Country;
	}

	string getcurrencycode() {
		return CurrenyCode;
	}

	string getcurrencyname() {
		return CurrenyName;
	}
	float getRate() {
		return Rate;
	}
	bool isEmpty() {
		return (_Mode == enMode::Emptymode);
	}
	
	static vector<clsCurrency> _loaddatefromfiletoobject(string filename) {
		fstream myfile;
		vector<clsCurrency>vcurrency;
		string line;
		myfile.open(filename, ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsCurrency currencyrecord = _convertfromlinetoobject(line);
				vcurrency.push_back(currencyrecord);

			}
			myfile.close();
		}
		return vcurrency;
	}

	static vector<clsCurrency>Getlistcurrency() {
		return _loaddatefromfiletoobject("Currencies");
	}
	void _Update(float NewRate) {
		vector<clsCurrency>vcurrency = _loaddatefromfiletoobject("Currencies");
		for (clsCurrency& c : vcurrency) {
			if (c.CurrenyCode ==getcurrencycode()) {
				c.Rate = NewRate;
				break;
			}

		}
		_saveclientdatatofile(vcurrency);
	Rate = NewRate;

	}
	 static clsCurrency GetemptyCurrency() {
	return 	  clsCurrency(enMode::Emptymode, "", "", "", 0);
	}


	static clsCurrency FindBycountry(string country) {
		fstream myfile;
		string line;
		myfile.open("Currencies", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsCurrency c = _convertfromlinetoobject(line);
				if (c.Country == country) {
					myfile.close();
					return c;
				}
			}
			myfile.close();

		}
		return 	GetemptyCurrency();
	}
	static clsCurrency FindBycode(string currencycode) {
		fstream myfile;
		string line;
		myfile.open("Currencies", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsCurrency c = _convertfromlinetoobject(line);
				if (c.CurrenyCode == currencycode) {
					myfile.close();
					return c;
				}
			}
			myfile.close();

		}
		return 	GetemptyCurrency();
	}

static	bool IsCurrencyEXIST(string CurrenyCode){
		clsCurrency c = clsCurrency::FindBycode(CurrenyCode);
		return (!c.isEmpty());
}

float ConverttoUSD(float Amount) {
	return float(Amount / getRate());
	}
float ConverttoOtherCurrency(float Amount, clsCurrency currency2) {
	float AmountinUSD = ConverttoUSD(Amount);
	if (currency2.CurrenyCode == "USD") {
		return AmountinUSD;
	}
	else {

		return float (AmountinUSD * currency2.getRate());
	}
}
};

