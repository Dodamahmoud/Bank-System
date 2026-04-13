#pragma once
#include"clsCurrency.h"
#include"clsScreen.h"
#include"clsInputValidate.h"
#include <iomanip>


class clsCalculator:protected clsScreen

{

	static float _ReadAmount()
	{
		cout << "\nEnter a maount: ";
		float maount = 0;

		maount = clsInputValidate::ReadFloatNumber();
		return maount;
	}

	 static clsCurrency getcurrency(string message) {
		string Currencycode = "";
		cout << message;

		Currencycode = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyEXIST(Currencycode)) {
			cout << "Currency Not Found ,Please enter another one\n";
			Currencycode = clsInputValidate::ReadString();

		}
		clsCurrency currency = clsCurrency::FindBycode(Currencycode);
		return currency;
	}


	 static void PrintCurrencycard(clsCurrency currency, string title = "")
	{
		 cout << title << "\n";
		 cout << "----------------------------------------------------\n";

		cout << left<<"Country: " << currency.Country << endl;
		cout << left << "CurrenyCode: " << currency.CurrenyCode << endl;
		cout << left << "CurrenyName: " << currency.CurrenyName << endl;
		cout << left << "Rate: " << currency.Rate << endl;
		cout << "----------------------------------------------------\n";
	}
	static void _printcalcualtionResult(float amount,clsCurrency currency1 ,clsCurrency currency2) {
		PrintCurrencycard(currency1, "Conver From");
		float amountInUSD = currency1.ConverttoUSD(amount);
		cout << amount << " " << currency1.getcurrencycode() << " = " << amountInUSD << " USD";
		if (currency2.getcurrencycode() =="USD") {
			return;
		}
		cout << "convert Fron USD to ";
		PrintCurrencycard(currency1, "Conver to");

		cout << amount << " " << currency1.getcurrencycode() << " = " << currency2.ConverttoOtherCurrency(amount, currency2) <<" " << currency2.getcurrencycode();
	}

public :

	static	void ShowCalculatorCurrencyScreen() {
		char answer = 'y';
		while (answer == 'y' || answer == 'Y') {
			system("cls");
			DrawScreenHeader("update Rate Currency");
			clsCurrency currencyFrom = getcurrency("Please Enter Currency 1 code\n");

			clsCurrency currencyTO = getcurrency("Please Enter Currency 2 code\n");
			float amount = _ReadAmount();
			_printcalcualtionResult(amount, currencyFrom, currencyTO);
			cout << " \n Do you want to perform another Calcualtor \n";
			cin >> answer;
		}
	}

};

