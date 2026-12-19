#pragma once

#pragma once

#ifndef BASIC_LIB
#define BASIC_LIB
#include <iostream>
#include <string>
#endif

#include "Address.h"
using namespace std;

class Contact {
private:
	string first_name;
	string last_name;
	string mobile_number;
	string email_address;
	Address* address;
	static int id_generator;
	int contact_id;
public:
	bool equals(Contact contact);
	Contact* copy_contact();
	Contact();
	Contact(string first_name, string last_name, string mobile_number, string email_address, Address* address);

	void set_first_name(string first_name);
	void set_last_name(string last_name);
	void set_mobile_number(string mobile_number);
	void set_email_address(string email_address);
	void set_address(Address address);
	void set_contact_id(int contact_id);
	friend ostream& operator<<(ostream& out, Contact& contact);
	friend istream& operator>>(istream& in, Contact& contact);
	string get_first_name();
	string get_last_name();
	string get_mobile_number();
	string get_email_address();
	int get_id();
	Address* get_address();

};
