#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsDeleteUser : protected clsScreen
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
public:
   static  void ShowDeleteUser() {
       
       DrawScreenHeader("\t\tDelete User");
      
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

        cout << "Delete User Info\n";
        cout << "--------------------------\n";
        cout << "Do you want to delete that user [y/n]? ";
        cin >> answer;

        if (answer == 'Y' || answer == 'y') {

            if (user.Delete()) {
                cout << "Deleted successfully\n";
                PrintUser(user);
            }
            else {
                cout << "Error: User wasn't deleted\n";
            }
        }
        else {
            cout << "Delete cancelled\n";
        }
    } 
};

