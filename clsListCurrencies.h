#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include <iomanip>

class clsListCurrencies :protected clsScreen

{



    static void PrintCurrencydata(clsCurrency clsCurrency)
    {
        cout << "| " << setw(25) << left << clsCurrency.Country;
        cout << "| " << setw(25) << left << clsCurrency.CurrenyCode;
        cout << "| " << setw(30) << left << clsCurrency.CurrenyName;
        cout << "| " << setw(12) << left << clsCurrency.Rate;
    }

public:
    static void ShowListCurrencies() {
        vector<clsCurrency> vCurrencies = clsCurrency::Getlistcurrency();

        string title = "\t\tCurrencies List\n";
        string subtitle = "\tCurrency List ( " + to_string(vCurrencies.size()) + "  ) User(s).";

        DrawScreenHeader(title, subtitle);
       
        cout << "\n__________________________________________________________________\n" << endl;

        cout << "| " << left << setw(25) << "Country ";
        cout << "| " << left << setw(25) << "Country Code";
        cout << "| " << left << setw(30) << "Name";
        cout << "| " << left << setw(12) << "Rate /(1$)";

        cout << "\n__________________________________________________________________\n" << endl;

        if (vCurrencies.size() == 0)
            cout << "\t\t\t\tNo Currencies Available In the System!";
        else
            for (clsCurrency Currency : vCurrencies)
            {
                PrintCurrencydata(Currency);
                cout << endl;
            }

        cout << "\n__________________________________________________________________\n" << endl;
    }


};

