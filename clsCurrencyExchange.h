#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include <iomanip>
#include"clsListCurrencies.h"
#include"clsUpdateCurrency.h"
#include"clsFindCurrency.h"
#include"clsCalculator.h"
class clsCurrencyExchange :protected clsScreen
{
private:
	 static enum enMainCurrencyOptions {
		eListCurrencies = 1, eFindCurrency = 2, eUpdateCurrency = 3,
        eCurrencyClacualtor =4
        ,eMainMenu = 5
	};
	static  short ReadMainMenueOption() {
		int number = 0;
		cout << "Please enter number from  [1] to [5]\n";
		number = clsInputValidate::ReadIntNumberBetween(1, 5, "Number is not within range, Enter again:");
		return (number);
	}




    static void GoBackToMainMenue()
    {
        cout << "\n\nPress any key to go back Main Menue Screen...";
        system("pause");
        ShowMainCurrencyexchangeScreen();

    }
    
    static void ShowListCurrencies() {
        clsListCurrencies::ShowListCurrencies();
    }
    static void ShowFindCurrency() {
        clsFindCurrency::ShowFindCurrencyScreen();
    }
    static void ShowUpdateCurrency() {
        clsUpdateCurrency::ShowUpdateCurrenciesScreen();
    }
    static void ShowCurrencyCalculator() {
        clsCalculator::ShowCalculatorCurrencyScreen();
    }
    static void ShowMainMenu() {
    }

  

    static  void PerfromMainCUrrencyOption(enMainCurrencyOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainCurrencyOptions::eListCurrencies:
        {
            system("cls");
            ShowListCurrencies();
            GoBackToMainMenue();
            break;
        }
        case enMainCurrencyOptions::eFindCurrency:
            system("cls");
            ShowFindCurrency();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eUpdateCurrency:
            system("cls");
            ShowUpdateCurrency();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eCurrencyClacualtor:
            system("cls");
            ShowCurrencyCalculator();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eMainMenu:
            system("cls");
            GoBackToMainMenue();
            break;

       

        }

    }

	public:
		static void ShowMainCurrencyexchangeScreen() {
            system("cls");
		string Title = "\ Currency Exhange Menu";

		DrawScreenHeader(Title);

		cout << setw(37) << left << "" << "\t[ 1 ] List Currencies\n";
		cout << setw(37) << left << "" << "\t[ 2 ] Find Currency \n";
		cout << setw(37) << left << "" << "\t[ 3 ] Update Currency \n";
		cout << setw(37) << left << "" << "\t[ 4 ] Currency Calculator\n";
		cout << setw(37) << left << "" << "\t[ 9 ] Main Menu \n";

		PerfromMainCUrrencyOption((enMainCurrencyOptions)ReadMainMenueOption());

	}

};