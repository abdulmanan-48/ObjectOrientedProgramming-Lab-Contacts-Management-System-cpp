#include "Address.h"
#include "Address.h"

Address::Address(string house, string street, string city, string country)
{
    this->house = house;
    this->street = street;
    this->city = city;
    this->country = country;
}
Address::Address()
{
    this->house = " ";
    this->street = " ";
    this->city = " ";
    this->country = " ";
}

string Address::get_house()
{
    return house;
}
string Address::get_street()
{
    return street;
}
string Address::get_city()
{
    return city;
}
string Address::get_country()
{
    return country;
}
void Address::set_house(string house)
{
    this->house = house;
}
void Address::set_street(string street)
{
    this->street = street;
}
void Address::set_city(string city)
{
    this->city = city;
}
void Address::set_country(string country)
{
    this->country = country;
}

bool Address::equals(const Address& address)
{
    if (this->house == address.house &&
        this->street == address.street &&
        this->city == address.city &&
        this->country == address.country)
    {
        return true;
    }
    else
        return false;
}

void Address::print_address()
{
    cout << this->house << "," << this->street << "," << this->city << "," << this->country << endl;
}

Address Address::copy_address()
{
    Address* copied_address = new Address;
    copied_address->set_house(this->get_house());
    copied_address->set_street(this->get_street());
    copied_address->set_city(this->get_city());
    copied_address->set_country(this->get_country());
    return *copied_address;
}

istream& operator>>(istream& in, Address& address)
{

    string house, street, city, country;

    cout << "Enter house: ";
    getline(in, house);

    cout << "Enter street: ";
    getline(in, street);

    cout << "Enter city: ";
    getline(in, city);

    cout << "Enter country: ";
    getline(in, country);

    address.set_house(house);
    address.set_street(street);
    address.set_city(city);
    address.set_country(country);

    return in;
}

ostream& operator<<(ostream& out, Address& address)
{
    out << address.house << " , " << address.street << " , " << address.city << " , " << address.country << endl;
    return out;
}