#pragma once
#include <iostream>
#include"clsUser.h"
#include"clsDate.h"
#include"Global.h"

using namespace std;

class clsScreen
{
public:
	static void DrawScreenHeader(string title, string subtitle = "") {
		cout << "\t\t\t\t=====================================================\n";
		cout << "\t\t\t\t" << title << endl;
		if (subtitle != "") {
			cout << "\t\t\t\t" << subtitle << endl;
		}
		cout << "\t\t\t\t=====================================================\n";
		cout << "\t\t\t\t" << CurrentUser.username << endl;
		cout << "\t\t\t\t" << clsDate::DateToString(clsDate()) << endl;

		cout << "\t\t\t\t=====================================================\n";

	}

	static	bool checkacessright(clsUser::enPermissions permission) {
			if (! CurrentUser.CheckAccessPermission(permission)) {
				cout << "\t\t\t\t\n";
				cout << "\t\t\t\t" << "Acess Denied,contact your Admin \n" << endl;
				return false;
			}
			else {
				return true;
			}



}


};

