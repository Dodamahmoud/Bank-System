#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsListUser.h"
#include "clsAddUser.h"
#include "clsDeleteUser.h"

#include "clsUpdate.h"
#include "clsFindUser.h"
#include "Global.h"
#include <iomanip>
class clsMainscreen;
class clsManageUsers :protected clsScreen
{
private:
    enum enManageUserOptions {
        elistuser = 1, eAddNewuser = 2,
        eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5,  eLogOut = 6
    };

    static short ReadmanageuserOption()
    {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choice = clsInputValidate::ReadshortNumberBetween(1, 6, "Enter Number between 1 to 6? ");
        return Choice;
    }


    static void _ShowListUser()
    {
        clsListUser::ShowAllUserScreen();
    }

    static void ShowAddNewUser()
    {
        clsAddUser::AddNewUser();
    }

    static void _ShowDeletetUser()
    {
        clsDeleteUser::ShowDeleteUser();
    } 
    static void _ShowUpdatetUser()
    {
        clsUpdate::ShowUpdateUser();
    } 
    static void _ShowFindtUser()
    {
        clsFindUser::ShowFindUser();
    }
    static void _LogOut()
    {
    }
    static void _GoBackToManageUser()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause");
        ShowManageUser();

    }

    static void _PerformMangeUserOption(enManageUserOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enManageUserOptions::elistuser:
        {
            system("cls");
            _ShowListUser();
            _GoBackToManageUser();
            break;
        }

        case enManageUserOptions::eAddNewuser:
        {
            system("cls");
            ShowAddNewUser();
            _GoBackToManageUser();
            break;
        }

        case enManageUserOptions::eDeleteUser:
        {
            system("cls");
            _ShowDeletetUser();
            _GoBackToManageUser();
            break;
        }
        case enManageUserOptions::eUpdateUser:
        {
            system("cls");
            _ShowUpdatetUser();
            _GoBackToManageUser();
            break;
        }

        case enManageUserOptions::eFindUser:
        {
            system("cls");
            _ShowFindtUser();
            _GoBackToManageUser();
            break;
        }
        case enManageUserOptions::eLogOut:
        {

            break;
        }
        }


    }



public:


    static void ShowManageUser()
    {


        system("cls");
        if (!checkacessright(clsUser::enPermissions::pManageUsers)) {
            return;

        }

        DrawScreenHeader("\t Manage Users");
       
        cout << setw(37) << left << "" << "\t[1] List User.\n";
        cout << setw(37) << left << "" << "\t[2] Add New user.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(33) << left << "" << "===========================================\n";

        _PerformMangeUserOption((enManageUserOptions)ReadmanageuserOption());
    }






};

