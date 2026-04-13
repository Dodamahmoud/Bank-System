#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsShowClientList.h"
#include "clsAddClient.h"
#include "clsDeleteClients.h"
#include "clsUpdateClients.h"
#include "clsFindClients.h"
#include "clsTransactionsScreen.h"
#include"clsManageUsers.h"
#include"clsLoginRegister.h"
#include"clsCurrencyExchange.h"
#include <iomanip>
#include "Global.h"

using namespace std;


class clsMainscreen: protected clsScreen
{
private:
    enum enMainCurrencyOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7,eLoginRegister=8,  eCurrencyexchange=9, eExit = 10
    };

   static  short ReadMainMenueOption() {
        int number=0;
        cout << "Please enter number from  [1] to [10]\n";
        number = clsInputValidate::ReadIntNumberBetween(1, 10, "Number is not within range, Enter again:");
        return (number);
    }

   static void GoBackToMainMenue()
    {
        cout << "\n\nPress any key to go back Main Menue Screen...";
        system("pause");
         ShowMainScreen();

    } 
   static void ShowAllClientsScreen() {
       clsShowClientList::ShowAllClientsScreen();
   }  
   static void ShowAddNewClientsScreen() {
       clsAddClient::AddNewClient();
   }
   static void ShowDeleteClientScreen() {
       clsDeleteClients::DeleteClient();
   }
   static void ShowUpdateClientScreen() {
       clsUpdateClients::UpdateClients();
   }
   static void ShowFindClientScreen() {
       clsFindClients::FindClient();
   }
   static void ShowTransactionsMenue() {
       clsTransactionsScreen::ShowTransactionsMenue();
   }

   static void ShowManageUsersMenue() {
       clsManageUsers::ShowManageUser();

   }
   static void ShoweLoginRegister() {
       clsLoginRegisterScreen::ShowLoginRegisterScreen();

   }
   static void ShoweeCurrencyexchangeScreen() {
       clsCurrencyExchange::ShowMainCurrencyexchangeScreen();

   }
   static void Logout() {
       CurrentUser = clsUser::Find("", "");
   }


  static  void PerfromMainMenueOption(enMainCurrencyOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainCurrencyOptions::eListClients:
        {
            system("cls");
            ShowAllClientsScreen();
            GoBackToMainMenue();
            break;
        }
        case enMainCurrencyOptions::eAddNewClient:
            system("cls");
            ShowAddNewClientsScreen();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eDeleteClient:
            system("cls");
            ShowDeleteClientScreen();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eUpdateClient:
            system("cls");
            ShowUpdateClientScreen();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eFindClient:
            system("cls");
            ShowFindClientScreen();
            GoBackToMainMenue();
            break;

        case enMainCurrencyOptions::eShowTransactionsMenue:
            system("cls");
            ShowTransactionsMenue();
            GoBackToMainMenue();

            break;

        case enMainCurrencyOptions::eManageUsers:
            system("cls");
            ShowManageUsersMenue();
            GoBackToMainMenue();

            break;
        case enMainCurrencyOptions::eLoginRegister:
            system("cls");
            ShoweLoginRegister();
            GoBackToMainMenue();

            break;
        case enMainCurrencyOptions::eCurrencyexchange:
            system("cls");
            ShoweeCurrencyexchangeScreen();
            GoBackToMainMenue();

            break;
        case enMainCurrencyOptions::eExit:
            system("cls");
            // ShowEndScreen();
            Logout();

            break;
        }

    }
public:
	static void ShowMainScreen() {
		system("cls");
		cout << "\t\t=================================================================\n";
		cout << "\t\t\t                     Main Screen                           \n";
		cout << "\t\t=================================================================\n";
		cout << setw(37) << left << "" << "\t[ 1 ] Show Client List\n";
		cout << setw(37) << left << "" << "\t[ 2 ] ADD Client \n";
		cout << setw(37) << left << "" << "\t[ 3 ] Delete Client \n";
		cout << setw(37) << left << "" << "\t[ 4 ] Update Client info\n";
        cout << setw(37) << left << "" << "\t[ 5 ] Find Client \n";

		cout << setw(37) << left << "" << "\t[ 6 ] Transaction\n";
		cout << setw(37) << left << "" << "\t[ 7 ] Manage Users\n";		
        cout << setw(37) << left << "" << "\t[ 8 ] Login Rejester\n";
        cout << setw(37) << left << "" << "\t[ 9 ] Currency Exchange\n";

		cout << setw(37) << left << "" << "\t[ 10 ] Log Out \n";

		cout << "=====================================================================================\n";
		PerfromMainMenueOption((enMainCurrencyOptions)ReadMainMenueOption());
	                                                                   
	}
};

