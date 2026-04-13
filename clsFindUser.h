#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"
class clsFindUser : protected clsScreen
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
	static void ShowFindUser() {
		
		DrawScreenHeader("\t\tFind User ");
		
		string Username = "";
		cout << "Please Enter Username \n";
		Username = clsInputValidate::ReadString();
		while (!(clsUser::IsUserExist(Username))) {
			cout << "\nUser is  not found,choose another one\n";

			Username = clsInputValidate::ReadString();


		}
		clsUser user = clsUser::Find(Username);
		if (user.isEmpty()) {
			cout << "\User Not Found \n";
		}
		else {
			cout << "\User Found \n\n";
			PrintUser(user);

		}

		
	}


};

