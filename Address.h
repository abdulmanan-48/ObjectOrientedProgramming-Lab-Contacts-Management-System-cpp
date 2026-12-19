#pragma once
#pragma once

#include <iostream>
#include <string>
using namespace std;
class Address {
private:
	string house;
	string street;
	string city;
	string country;

public:
	bool equals(const Address& address);
	void print_address();
	Address copy_address();

	void set_house(string house);
	void set_street(string street);
	void set_city(string city);
	void set_country(string country);
	string get_house();
	string get_street();
	string get_city();
	string get_country();

	friend istream& operator>>(istream& in, Address& address);
	friend ostream& operator<<(ostream& out, Address& address);

	Address(string house, string street, string city, string country);
	Address();
};
