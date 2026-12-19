#include "Contact.h"
#include "Contact.h"

int Contact::id_generator = 1;
Contact::Contact(string first_name, string last_name, string mobile_number, string email_address, Address* address)
{
	this->first_name = first_name;
	this->last_name = last_name;
	this->mobile_number = mobile_number;
	this->email_address = email_address;
	this->address = address;
	this->contact_id = id_generator++;
}

Contact::Contact()
{
	this->first_name = " ";
	this->last_name = " ";
	this->mobile_number = " ";
	this->email_address = " ";
	this->address = new Address;
}
string Contact::get_first_name()
{
	return this->first_name;
}
string Contact::get_last_name()
{
	return this->last_name;
}
string Contact::get_mobile_number()
{
	return this->mobile_number;
}
string Contact::get_email_address()
{
	return this->email_address;
}
Address* Contact::get_address()
{
	return this->address;
}
int Contact::get_id()
{
	return contact_id;
}

void Contact::set_first_name(string first_name)
{
	if (first_name.size() != 0)
		this->first_name = first_name;
}
void Contact::set_last_name(string last_name)
{
	if (last_name.size() != 0)
		this->last_name = last_name;
}
void Contact::set_mobile_number(string mobile_number)
{
	if (mobile_number.size() != 0 && mobile_number.size() == 11)
		this->mobile_number = mobile_number;
}
void Contact::set_email_address(string email_address)
{
	if (email_address.size() != 0)
		this->email_address = email_address;
}
void Contact::set_address(Address address)
{
	*this->address = address;
}
void Contact::set_contact_id(int contact_id)
{
	this->contact_id = contact_id;
}

bool Contact::equals(Contact contact)
{
	if (this->first_name == contact.first_name &&
		this->last_name == contact.last_name &&
		this->mobile_number == contact.mobile_number &&
		this->email_address == contact.email_address &&
		this->address->equals(*contact.address))
	{
		return true;
	}
	return false;
}

Contact* Contact::copy_contact()
{
	Contact* new_contact = new Contact;
	new_contact->set_first_name(this->first_name);
	new_contact->set_last_name(this->last_name);
	new_contact->set_mobile_number(this->mobile_number);
	new_contact->set_email_address(this->email_address);
	new_contact->set_address(this->address->copy_address());
	new_contact->set_contact_id(this->contact_id);
	return new_contact;
}

ostream& operator<<(ostream& out, Contact& contact)
{
	out << "[" << contact.get_id() << "]\n";
	out << contact.first_name << " " << contact.last_name << " " << contact.mobile_number << " " << contact.email_address
		<< endl;
	out << *contact.address;
	return out;
}

istream& operator>>(istream& in, Contact& contact)
{
	string f_name, l_name, m_number, e_address;
	Address* address = new Address;
	cout << "Enter first name: ";
	getline(in, f_name);
	cout << "Enter last name: ";
	getline(in, l_name);
	cout << "Enter mobile number: ";
	getline(in, m_number);
	cout << "Enter email address: ";
	getline(in, e_address);
	in >> *address;
	contact.set_first_name(f_name);
	contact.set_last_name(l_name);
	contact.set_mobile_number(m_number);
	contact.set_email_address(e_address);
	contact.set_address(*address);
	return in;
}


