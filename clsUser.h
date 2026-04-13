#pragma once
#include <fstream>
#include "clsperson.h"
#include "clsString.h"
#include "clsBankClient.h"
#include "clsDate.h"

#include <vector>

using namespace std;

class clsUser : public clsperson
{


	enum enMode { Emptymode = 0, updatemode = 1, Addnewuser = 3 };
	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permission;
	bool Markfordelete;

	static clsUser getemptyUserobject() {

		return clsUser(enMode::Emptymode, " ", "", "", "", "", "", 0);
	}
	static clsUser _convertfromlinetoobject(string line) {
		vector<string>vstring = clsString::Split(line, "#//#");
		return clsUser(enMode::updatemode, vstring[0], vstring[1], vstring[2], vstring[3], vstring[4]
			, vstring[5], stoi(vstring[6]));

	}
	string _PrepareLogininRegester(string seperator="#//#") {
		string dataline = "";
		dataline += clsDate::GetSystemDateTimeString()+ seperator;
		dataline += _UserName + seperator;
		dataline += _Password + seperator;

		dataline += to_string(_Permission);
		return dataline;
	 }

	static string _convertobjecttoline(clsUser& User, string seperator = "#//#") {
		string dataline = "";
		dataline += User.firstname + seperator;
		dataline += User.lastname + seperator;
		dataline += User.email + seperator;
		dataline += User.phone + seperator;
		dataline += User.username + seperator;
		dataline += User.password + seperator;
		dataline += to_string(User.permission);
		return dataline;
	}

	static void _saveuserdatatofile(vector<clsUser>& vUsers) {
		fstream myfile;
		string line;
		myfile.open("users", ios::out);
		if (myfile.is_open()) {
			for (clsUser& user : vUsers) {
				if (user.Markfordelete == false) {
					line = _convertobjecttoline(user);
					myfile << line << endl;
				}

			}
			myfile.close();

		}

	}
	void _Update() {
		vector<clsUser> vUsers = _loaddatefromfiletoobject("users");
		for (clsUser& user : vUsers) {
			if (user.username == this->username) {
				user = *this;
				break;
			}
		}
		_saveuserdatatofile(vUsers);
	}

	void _adddatalinetofile(string line) {
		fstream myfile;
		myfile.open("users", ios::out | ios::app);
		if (myfile.is_open()) {

			myfile << line << endl;
		}
		myfile.close();


	}
	string contentFile = "users";
	void _AddNewUser() {

		_adddatalinetofile(_convertobjecttoline(*this));


	}

	struct stLoginRegisterRecord;
	static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#")
	{
		stLoginRegisterRecord LoginRegisterRecord;


		vector <string> LoginRegisterDataLine = clsString::Split(Line, Seperator);
		LoginRegisterRecord.DateTime = LoginRegisterDataLine[0];
		LoginRegisterRecord.UserName = LoginRegisterDataLine[1];
		LoginRegisterRecord.Password = LoginRegisterDataLine[2];                                                                                                                                                                                                                                                                                                                                                    
		LoginRegisterRecord.Permissions = stoi(LoginRegisterDataLine[3]);

		return LoginRegisterRecord;

	}


public:
	bool isEmpty() {
		return (_Mode == enMode::Emptymode);
	}
	enum enPermissions {
		pALL = -1,
		pListClients = 1,
		pAddNewClient = 2,
		pDeleteClient = 4,
		pUpdateClients = 8,
		pFindClient = 16,
		pTranactions = 32,
		pManageUsers = 64,
		pLoginRegIster = 128,
		ptransferLogin=256
	};
	
	clsUser(enMode Mode, string firstname, string lastname, string email, string phone,
		string UserName, string Password, int permission) :
		clsperson(firstname, lastname, email, phone) {
		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permission = permission;
		Markfordelete = false;
	}
	void setUserName(string UserName) {
		_UserName = UserName;

	}
	string getUserName() {
		return _UserName;
	}
	void setPassword(string Password) {
		_Password = Password;

	}
	string getPassword() {
		return _Password;
	}
	void setpermission(int permission) {
		_Permission = permission;

	}
	int getpermission() {
		return _Permission;
	}


	_declspec(property(get = getUserName, put = setUserName))string username;
	_declspec(property(get = getPassword, put = setPassword))string password;
	_declspec(property(get = getpermission, put = setpermission))int permission;
	static clsUser Find(string UserName) {

		fstream myfile;
		string line;
		myfile.open("users", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsUser User = _convertfromlinetoobject(line);
				if (User._UserName == UserName) {
					myfile.close();
					return User;
				}
			}
			myfile.close();

		}
		return getemptyUserobject();
	}
	static clsUser Find(string username, string password) {
		fstream myfile;
		string line;
		myfile.open("users", ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsUser user = _convertfromlinetoobject(line);
				if (user._UserName == username && user._Password == password) {
					myfile.close();
					return user;
				}

			}
			myfile.close();

		}
		return getemptyUserobject();
	}
	static vector<clsUser> _loaddatefromfiletoobject(string filename) {
		fstream myfile;
		vector<clsUser>vUsers;
		string line;
		myfile.open(filename, ios::in);
		if (myfile.is_open()) {
			while (getline(myfile, line)) {
				clsUser user = _convertfromlinetoobject(line);
				vUsers.push_back(user);

			}
			myfile.close();
		}
		return vUsers;
	}
	static clsUser GetNewClient(string username) {
		return clsUser(Addnewuser, " ", "", "", "", username, "", 0);
	}
	static vector<clsUser>Getlistusers() {
		return _loaddatefromfiletoobject("users");
	}
	static bool IsUserExist(string username) {
		clsUser user = clsUser::Find(username);
		return (!(user.isEmpty()));
	}
	static bool IsUserExist(string username,string password) {
		clsUser user = clsUser::Find(username,password);
		return (!(user.isEmpty()));
	}
		enum saveUserresult {
			enEmptysave = 1, ensceessedsave = 2, svFaildAccountNumberExists = 3
		};
		saveUserresult Save() {
			switch (_Mode) {
			case enMode::Emptymode: {
				return saveUserresult::enEmptysave;
				break;
			}
			case enMode::updatemode: {
				_Update();
				return saveUserresult::ensceessedsave;
				break;
			}
			case enMode::Addnewuser: {
				if (clsBankClient::IsClientExit(username)) {
					return saveUserresult::svFaildAccountNumberExists;
					break;
				}
				else {
					_AddNewUser();
					return saveUserresult::ensceessedsave;
					break;
				}
			}
			}
		}
		  bool Delete() {

			vector<clsUser> vUsers = _loaddatefromfiletoobject("users");

			for (clsUser& user : vUsers) {

				if (user._UserName == _UserName) {
					user.Markfordelete = true;
					break;
				}
			}

			_saveuserdatatofile(vUsers);

			*this = getemptyUserobject();

			return true;
		}
		  bool CheckAccessPermission(enPermissions Permission)
		  {
			  if (this->permission == enPermissions::pALL)
				  return true;

			  if ((Permission & this->permission) == Permission)
				  return true;
			  else
				  return false;

		  }
		     void RegesterLogin() {
			  string Dateline = _PrepareLogininRegester();
			  fstream MyFile;
			  MyFile.open("LoginRegister.txt", ios::out | ios::app);

		
				  if (MyFile.is_open())
				  {

					  MyFile << Dateline << endl;

					  MyFile.close();
				  }

			  }
		static	 struct stLoginRegisterRecord
			 {
				 string DateTime;
				 string UserName;
				 string Password;
				 int Permissions;

			 };
			 struct stLoginRegisterRecord;


			 
			 static  vector <stLoginRegisterRecord> GetLoginRegisterList()
			 {
				 vector <stLoginRegisterRecord> vLoginRegisterRecord;

				 fstream MyFile;
				 MyFile.open("LoginRegister.txt", ios::in);//read Mode

				 if (MyFile.is_open())
				 {

					 string Line;

					 stLoginRegisterRecord LoginRegisterRecord;

					 while (getline(MyFile, Line))
					 {

						 LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(Line);

						 vLoginRegisterRecord.push_back(LoginRegisterRecord);

					 }

					 MyFile.close();

				 }

				 return vLoginRegisterRecord;

			 }
			

		};