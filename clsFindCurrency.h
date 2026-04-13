#pragma once
#include"clsCurrency.h"
#include"clsScreen.h"
#include"clsInputValidate.h"
#include <iomanip>

class clsFindCurrency:protected clsScreen


{
	static void PrintCurrencydata(clsCurrency currency)
	{
		cout << "| " << setw(25) << left << currency.Country<<endl;
		cout << "| " << setw(25) << left << currency.CurrenyCode<<endl;
		cout << "| " << setw(30) << left << currency.CurrenyName<<endl;
		cout << "| " << setw(12) << left << currency.Rate<<endl;
	}


enum enFindCurrency{ ecode = 1,eCountry=2};
 static enFindCurrency findbycountryorcode() {
	short choose;
	cout << "Find By [1] Code or [2] Country\n";
	cin >> choose;
	return enFindCurrency(choose);
}
static void _ShowResults(clsCurrency Currency)
{
	if (!Currency.isEmpty())
	{
		cout << "\nCurrency Found :-)\n";
		PrintCurrencydata(Currency);
	}
	else
	{
		cout << "\nCurrency Was not Found :-(\n";
	}
}
public:
	static void ShowFindCurrencyScreen() {
		DrawScreenHeader("Find Currency");
		enFindCurrency option = findbycountryorcode();
		if (option == enFindCurrency::ecode) {
			cout << "please Enter Code\n";
		 string	code = clsInputValidate::ReadString();
			clsCurrency currency = clsCurrency::FindBycode(code);
			_ShowResults(currency);

}
		else {
			cout << "please Enter Code\n";
			string	country = clsInputValidate::ReadString();
			clsCurrency currency = clsCurrency::FindBycountry(country);
			_ShowResults(currency);

		
		}
	}
};

