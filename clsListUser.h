#pragma once
#include <iostream>
#include <vector>
#include <iomanip>

#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

using namespace std;

class clsListUser : protected clsScreen
{
    static void PrintClientRecordLine(clsUser User)
    {
        cout << "| " << setw(15) << left << User.username;
        cout << "| " << setw(25) << left << User.FullName();
        cout << "| " << setw(15) << left << User.phone;
        cout << "| " << setw(12) << left << User.password;
        cout << "| " << setw(10) << left << User.permission;
    }

public:
    static void ShowAllUserScreen() {
        vector<clsUser> vUsers = clsUser::Getlistusers();

        string title = "\t\tMain Users List\n";
        string subtitle = "\tUsers List ( " + to_string(vUsers.size()) + "  ) User(s).";

        DrawScreenHeader(title, subtitle);
        if (!checkacessright(clsUser::enPermissions::pListClients)) {
            return;

        }
        cout << "\n__________________________________________________________________\n" << endl;

        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(25) << "Full Name";
        cout << "| " << left << setw(15) << "Phone";
        cout << "| " << left << setw(12) << "Password";
        cout << "| " << left << setw(10) << "Permission";

        cout << "\n__________________________________________________________________\n" << endl;

        if (vUsers.size() == 0)
            cout << "\t\t\t\tNo Users Available In the System!";
        else
            for (clsUser user : vUsers)
            {
                PrintClientRecordLine(user);
                cout << endl;
            }

        cout << "\n__________________________________________________________________\n" << endl;
    }
};