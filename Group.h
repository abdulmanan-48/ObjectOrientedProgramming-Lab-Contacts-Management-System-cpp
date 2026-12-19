#pragma once
#pragma once

#include"ContactsBook.h"
#include<iostream>
#include<string>
using namespace std;
class group
{
public:
	string name;
	Contact* group_contacts;
	int grp_contact_count, group_size;
	static int grp_id_generator;
	int group_id;
	group();
	group(string n, int x);
	void add_contact(const Contact& contact);
	void resize_list();
	bool full();
	void display_group_info();
	void display_group_contacts();
	void delete_contact(int x);
};
