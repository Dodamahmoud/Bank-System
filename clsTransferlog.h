#pragma once
#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"

#include <iomanip>
#include "clsBankClient.h"

class clsTransferlog:protected clsScreen{
    private:

        static void PrintTransferRecordLine(clsBankClient::stTransferlogRecord TransferlogRecord)
        {

            cout << setw(8) << left << "" << "| " << setw(35) << left << TransferlogRecord.date;
            cout << "| " << setw(20) << left << TransferlogRecord.srcAccountNumber;
            cout << "| " << setw(20) << left << TransferlogRecord.desAccountNumber;
            cout << "| " << setw(10) << left << TransferlogRecord.amount;
            cout << "| " << setw(10) << left << TransferlogRecord.srccountbalance;
            cout << "| " << setw(10) << left << TransferlogRecord.descountbalance;
            cout << "| " << setw(10) << left << TransferlogRecord.UserName;

        }

public:

    static void ShowTransferLogScreen()
    {

        if (!checkacessright(clsUser::enPermissions::ptransferLogin))
        {
            return;// this will exit the function and it will not continue
        }


        vector <clsBankClient::stTransferlogRecord> VTransferlogRecord = clsBankClient::GetTransferloginList();

        string Title = "\tLogin transfer List Screen";
        string SubTitle = "\t\t(" + to_string(VTransferlogRecord.size()) + ") Record(s).";

        DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(35) << "Date/Time";
        cout << "| " << left << setw(20) << "UserName";
        cout << "| " << left << setw(20) << "Password";
        cout << "| " << left << setw(10) << "Permissions";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (VTransferlogRecord.size() == 0)
            cout << "\t\t\t\tNo Transfer Available In the System!";
        else

            for (clsBankClient::stTransferlogRecord Record : VTransferlogRecord)
            {

                PrintTransferRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }





};

