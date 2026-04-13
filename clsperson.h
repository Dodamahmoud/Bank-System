#pragma once
#include <iostream>
#include <fstream>


using namespace std;
    class clsperson {
        string Firstname;
        string Lastname;
        string Email;
        string Phone;
       
    public:
        clsperson(string firstname, string lastname, string email, string phone) {
            Firstname = firstname;
            Lastname = lastname;
            Email = email;
            Phone = phone;
        }
        void setfirstname(string firstname) {
            Firstname = firstname;

        }
        string getFirstname() {
            return Firstname;
        }
        void setlastname(string lastname) {
            Lastname = lastname;

        }
        string getLastname() {
            return Lastname;
        }
        void setemail(string email) {
            Email = email;

        }
        string getEmail() {
            return Email;
        }
        void setphone(string phone) {
            Phone = phone;

        }
        string getphone() {
            return Phone;
        }
        string FullName() {
            return Firstname + " " + Lastname;
        }
        _declspec(property(get = getFirstname, put = setfirstname))string firstname;
        _declspec(property(get = getLastname, put = setlastname))string lastname;
        _declspec(property(get = getEmail, put = setemail))string email;
        _declspec(property(get = getphone, put = setphone))string phone;

    };



