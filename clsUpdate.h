#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsUpdate : protected clsScreen
{
    static void PrintUser(clsUser& user) {
        cout << "First Name " << user.firstname << endl;
        cout << "Last  Name " << user.lastname << endl;
        cout << "Email      " << user.email << endl;
        cout << "Phone      " << user.phone << endl;
        cout << "User Name  " << user.username << endl;
        cout << "Password   " << user.password << endl;
        cout << "Permission " << user.permission << endl;
    }
    static void ReadUserInfo(clsUser& user) {
        cout << "Enter First Name \n";
        user.firstname = clsInputValidate::ReadString();
        cout << "Enter Last Name \n";
        user.lastname = clsInputValidate::ReadString();
        cout << "Enter Email \n";
        user.email = clsInputValidate::ReadString();
        cout << "Enter Phone \n";
        user.phone = clsInputValidate::ReadString();
        cout << "Enter Password \n";
        user.password = clsInputValidate::ReadString();
        cout << "Enter Permission \n";
        user.permission =_ReadPermissionsToSet();
    }
    static int _ReadPermissionsToSet()
    {

        int Permissions = 0;
        char Answer = 'n';


        cout << "\nDo you want to give full access? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : \n ";

        cout << "\nShow Client List? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {


            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\nAdd New Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\nDelete Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\nTransactions? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }
        cout << "\nogin Register? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pLoginRegIster;
        }

        return Permissions;

    }

public:
    static void ShowUpdateUser() {
       
        DrawScreenHeader("\t\t Show Update User");
      
        string username = "";
        cout << "Please Enter User Name\n";
        username = clsInputValidate::ReadString();

        while (!(clsUser::IsUserExist(username))) {
            cout << "\nUser not found, choose another one\n";
            username = clsInputValidate::ReadString();
        }

        clsUser user = clsUser::Find(username);

        char answer = 'n';
        PrintUser(user);

        cout << "Update User Info\n";
        cout << "--------------------------\n";
        cout << "Do you want to Update that user [y/n]? ";
        cin >> answer;

        if (answer == 'Y' || answer == 'y') {


            ReadUserInfo(user);

            clsUser::saveUserresult SaveResult;

            SaveResult = user.Save();

            switch (SaveResult)
            {
            case  clsUser::saveUserresult::ensceessedsave:
            {
                cout << "\nUser Updated Successfully :-)\n";

                PrintUser(user);
                break;
            }
            case clsUser::saveUserresult::enEmptysave:
            {
                cout << "\nError User was not saved because it's Empty";
                break;

            }

            }

        }
    }

    };