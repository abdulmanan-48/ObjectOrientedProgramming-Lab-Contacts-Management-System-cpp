#pragma once
#pragma once

#include "Address.h"
#include "Contact.h"
#include<fstream>
#include<iomanip>
#include <limits>
#ifndef BASIC_LIB
#define BASIC_LIB
#include <iostream>
#include <string>
#endif // !BASIC_LIB
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class HistoryObject
{
private:
	string search_string;
	time_t timestamp;

public:
	HistoryObject() {};
	HistoryObject(const string& search_str);
	const string& get_search_string() const;
	time_t get_timestamp() const;
	friend ostream& operator<<(ostream& out, HistoryObject& obj);
	void output_time();
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class SearchHistory
{
private:
	HistoryObject* history_list;
	int size;
	int list_capacity;
public:
	SearchHistory(int capacity = 10);
	void add_search_history(const string& search_str);
	HistoryObject* get_search_history();
	int get_size();
	void resize();
	void save_to_file(string file_name);
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ContactsBook
{
private:
	Contact* contacts_list;
	int size_of_contacts;
	int contacts_count;
	SearchHistory search_history;

public:

	Contact* search_contact(string first_name, string last_name);
	Contact* search_contact(string phone);
	Contact* search_contact(Address& address);
	Contact* search_contact_by_id(int id);
	Contact* copy_contact_list(Contact* contacts_list, int size_of_list);

	Contact not_advanced_search();
	Contact get_contact(int id);

	bool contains_keyword(Contact& obj, const string& srch_strng);
	bool contains_match(Contact& obj, string& search_string);

	ContactsBook(int size_of_list);
	ContactsBook() {}
	~ContactsBook();


	void print_contacts_unsorted();
	void print_contacts_sorted(string choice); // Only two choices first_name or last_name
	void merge_duplicates();						// Implement this function that finds and merges all the duplicates
	void load_from_file(string file_name);
	void save_to_file(string file_name);
	void view_contact(int index);
	void update_contact(int index);
	void delete_contact(int index);
	void managing_contacts();
	void add_contact(const Contact& contact);
	void view_search_history();
	void search_contacts_by_string(string& srch_strng);
	void search_contacts_by_keyword(string& srch_strng);
	void advanced_search();
	void complete_search();

	int find_index_by_id(int id);
	int total_contacts();

private:
	bool full();
	void resize_list();
	void sort_contacts_list(Contact* contacts_list, string choice);
};

