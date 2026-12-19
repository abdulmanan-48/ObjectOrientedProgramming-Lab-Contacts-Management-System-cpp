#pragma once
#include<iostream>
#include<string>
#include<fstream>
#include"Group.h"
#include"ContactsBook.h"

using namespace std;

class Group_list
{
private:
	int grp_list_size;
	int grps_count;
	group* list_of_grps;
public:
	Group_list();
	Group_list(int choice);
	~Group_list();
	void add_group(const group& Group);
	void display_groups();
	void manage_group(int groupID, ContactsBook& contact_book);
	void write_to_file(const string& filename);
};
