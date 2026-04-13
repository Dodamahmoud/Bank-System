#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"

#include "clsInputValidate.h"
#include "clsMainscreen.h"
#include "Global.h"

class clsLoginScreen:protected clsScreen
{
public:
	 static bool Login() {
		 DrawScreenHeader("\t\t\t Login Screen \n");

		 string username;
		 string password;
		 bool infaildlogin = false;
		 short infaildlogincount = 0;

		do {
			
			if (infaildlogin) {
				infaildlogincount++;
				cout << "Invaild Username / Password\n\n";
				cout << "You have " << (3 - infaildlogincount) << "Trials to Login\n\n";
				
			}

			if (infaildlogincount == 3) {
			
				cout << "You are locked after 3  Failed Trials\n\n";
				return false;
			}
			cout << "Enter UserName\n";
			cin >> username;
			cout << "Enter Password\n";
			cin >> password;

				CurrentUser = clsUser::Find(username, password);

			 infaildlogin = CurrentUser.isEmpty();
			

		} while (infaildlogin);
		CurrentUser.RegesterLogin();
		clsMainscreen::ShowMainScreen();
		return true;

	}


};

