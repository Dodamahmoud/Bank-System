#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include <iomanip>
using namespace std;

class clsUpdateCurrency:protected clsScreen
{
	static float _ReadRate()
	{
		cout << "\nEnter New Rate: ";
		float NewRate = 0;

		NewRate = clsInputValidate::ReadFloatNumber();
		return NewRate;
	}



	static void PrintCurrencydata(clsCurrency currency)
	{
		cout << "| " << setw(25) << left << currency.Country<<endl;
		cout << "| " << setw(25) << left << currency.CurrenyCode<<endl;
		cout << "| " << setw(30) << left << currency.CurrenyName << endl;
		cout << "| " << setw(12) << left << currency.Rate<<endl;
	}


	

public:
	static void ShowUpdateCurrenciesScreen() {
		DrawScreenHeader("Update Currencies");
		string Currencycode = "";
		cout << "Please Enter Currency Code\n";

		Currencycode = clsInputValidate::ReadString();
		while (!clsCurrency::IsCurrencyEXIST(Currencycode)){
		cout << "Currency Not Found ,Please enter another one\n";
		Currencycode = clsInputValidate::ReadString();

	}
	clsCurrency currency = clsCurrency::FindBycode(Currencycode);

	char answer = 'n';
	PrintCurrencydata(currency);
	cout << "--------------------------\n";
	cout << "Do you want to Update that Currency\n [y] or [n]\n?";
	cin >> answer;
	if (answer == 'Y' || answer == 'y') {

		cout << "\n\nUpdate currency Info:";
		cout << "\n____________________\n";

		currency._Update(_ReadRate());
		cout << "Currency Updated Successfully\n";
		PrintCurrencydata(currency);


	}
		}
};

