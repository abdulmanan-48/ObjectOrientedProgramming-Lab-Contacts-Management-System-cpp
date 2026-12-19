#include "ContactsBook.h"
#include "ContactsBook.h"

void ContactsBook::add_contact(const Contact& contact)
{
	if (full())
	{
		resize_list();
	}
	contacts_list[contacts_count++] = contact;
	this->save_to_file("contacts_record.txt");
	/*
		- Check if the list is full, if it is full call the resize function
		- If list is not full add the contact to the end of the array
		- (end means the place where last contact was inserted)
		- At start it will be 0th index as no contact has been inserted before so
		- count is zero (contacts_count member)
		- Increment the count
		- As inserted successfully, return 1
	*/
}

int ContactsBook::total_contacts()
{
	/*
	 *	Return the total contacts currently stored
	 */

	 /*
	  *	Remove this return -1; before writing your code
	  */
	return contacts_count;
}

bool ContactsBook::full()
{
	if (contacts_count == size_of_contacts)
	{
		return true;
	}
	else
		return false;
}

void ContactsBook::resize_list()
{
	Contact* resized_list = new Contact[size_of_contacts * 2];
	for (int i = 0; i < contacts_count; i++)
	{
		resized_list[i] = contacts_list[i];
	}
	delete[] contacts_list;
	contacts_list = resized_list;
	size_of_contacts *= 2;

	/*
	 *	Here you will resize the contact list, see example code given in lab manual to see how to resize arrays
	 *	You will allocate a temporary new array of double the current size and copy the contacts from
	 *       previous array to this array one by one, get the copy of each contact using copy_contact
	 *       function of Contact class
	 *	Delete the previous array
	 *	Assign the new temporary array to the contacts_list pointer
	 *	Updated the this->size_of_contacts with new size
	 */
}

Contact* ContactsBook::search_contact(string first_name, string last_name)
{
	string search = first_name + " " + last_name + " (searched by name)";
	this->search_history.add_search_history(search);
	bool located = false;
	Contact* temp_ptr = new Contact;
	for (int i = 0; i < contacts_count; i++)
	{
		if (contacts_list[i].get_first_name() == first_name && contacts_list[i].get_last_name() == last_name)
		{
			temp_ptr = contacts_list[i].copy_contact();
			located = true;
		}

	}
	if (!located)
	{
		cout << "No Contact found\n";
	}
	else
		return temp_ptr;
	/*
	 *	In all search functions perform the searching according the given parameter and return a copy of the contact using copy func
	 *	Remove this return nullptr; before writing your code
	 */
}

Contact* ContactsBook::search_contact(string phone)
{
	string search = phone + " (searched by mobile number)";
	this->search_history.add_search_history(search);
	bool located = false;
	Contact* temp_ptr = new Contact();
	for (int i = 0; i < contacts_count; i++)
	{
		if (contacts_list[i].get_mobile_number() == phone)
		{
			temp_ptr = contacts_list[i].copy_contact();
			located = true;
		}

	}
	if (!located)
	{
		cout << "No Contact found\n";
	}
	else
		return temp_ptr;

	/*
	 *	Remove this return nullptr; before writing your code
	 */
}

Contact* ContactsBook::search_contact(Address& address)
{
	string search = address.get_house() + "," + address.get_street() + "," + address.get_city() + "," + address.get_country() + " (by Address)\n";
	this->search_history.add_search_history(search);
	bool located = false;
	Contact* temp_ptr = new Contact();
	for (int i = 0; i < contacts_count; i++)
	{
		if (contacts_list[i].get_address()->equals(address))
		{
			temp_ptr = contacts_list[i].copy_contact();
			located = true;
		}

	}
	if (!located)
	{
		cout << "No Contact found\n";
	}
	else
		return temp_ptr;
	/*
	 *	Remove this return nullptr; before writing your code
	 */
}

ContactsBook::ContactsBook(int size_of_list)
{
	contacts_list = new Contact[size_of_list];
	size_of_contacts = size_of_list;
	contacts_count = 0;
	this->load_from_file("contacts_record.txt");

	/*
	 *	Initialize the contacts_list array, also initialize the size and count members accordingly
	 */
}

void ContactsBook::print_contacts_sorted(string choice)
{
	Contact* copied_contacts_list = copy_contact_list(contacts_list, contacts_count);
	sort_contacts_list(copied_contacts_list, choice);
	for (int i = 0; i < contacts_count; i++)
	{
		cout << copied_contacts_list[i];
		cout << setw(86) << setfill('-') << "-" << endl;
	}
	delete[] copied_contacts_list;
	/*
	 *	Create a copy of this->contacts_list array here (do it by creating a new function that returns copy)
	 *	Call the sort function sort_contacts_list to sort the newly created copy
	 *	This copy is created to avoid changing the original insertion order of contact list
	 *	Then print the contacts in following format:
	 *	[First Name] [Last Name] [Mobile] [Email]
	 *	Call the address print function to print address on next line
	 */
}

void ContactsBook::sort_contacts_list(Contact* contacts_list, string choice)
{

	size_t length = choice.length();
	for (int i = 0; i < length; i++)
	{
		choice[i] = tolower(choice[i]);
	}
	for (int i = 0; i < contacts_count; i++)
	{
		for (int j = 0; j < contacts_count - i - 1; j++)
		{
			if (((choice == "last name") && (contacts_list[j].get_last_name() > contacts_list[j + 1].get_last_name())) ||

				((choice == "first name") && (contacts_list[j].get_first_name() > contacts_list[j + 1].get_first_name())))
			{
				Contact temp = contacts_list[j];
				contacts_list[j] = contacts_list[j + 1];
				contacts_list[j + 1] = temp;
			}
		}
	}
	/*

/*
	You should not duplicate the code to sort based on choices
	Follow the strategy provided in manual/tutorial to avoid duplicating the code (Section B & E only)
	Sort by the fist letter of first name or last name as given in choice
*/
}

void ContactsBook::merge_duplicates()
{
	for (int i = 0; i < this->contacts_count - 1; i++)
	{
		for (int j = i + 1; j < this->contacts_count; j++)
		{
			if (contacts_list[i].equals(contacts_list[j]))
			{
				contacts_list[j] = contacts_list[contacts_count - 1];
				contacts_count--;
			}
		}
	}
	// Implement this function that finds and merges all the duplicates
	// Duplicate means exact equal
	// If there are three copies of a Contact, then only one should remain
	// For example: If total contact are 10, and 2 contacts are same, after removing duplicates
	// 9 contacts will be left; and the this->contacts_count of list will 9
	// At the end display contacts merged, and count of merged contacts
}

void ContactsBook::load_from_file(string file_name)
{
	ifstream fin;
	fin.open(file_name);
	bool limit = false;
	int number_of_contacts = 0;
	if (fin.is_open())
	{
		fin >> number_of_contacts;
		if (this->size_of_contacts >= number_of_contacts)
			limit = true;
		size_t capacity = (limit) ? number_of_contacts : this->size_of_contacts;
		fin.ignore();
		for (int i = 0; i < capacity; i++)
		{
			string first_name, last_name, mobile_number, email_address, house, street, city, country;
			getline(fin, first_name, ',');
			getline(fin, last_name, ',');
			getline(fin, mobile_number, ',');
			getline(fin, email_address, '\n');
			getline(fin, house, ',');
			getline(fin, street, ',');
			getline(fin, city, ',');
			getline(fin, country, '\n');
			Address* address = new Address(house, street, city, country);
			Contact contact(first_name, last_name, mobile_number, email_address, address);
			add_contact(contact);
		}
		fin.close();
	}
	else
	{
		cout << "File not found" << endl;
	}
	/*
	 *	Read contacts back from file in the same format
	 *	Read the contacts_count, and run a loop for this contacts_count and read the
	 *	contacts in the same format as you stored
	 *	Add them to contact book (this.add_contact function can be used)
	 *	Finally, close the file
	 */
}

void ContactsBook::save_to_file(string file_name)
{
	ofstream fout;
	fout.open(file_name, ios::trunc);
	if (fout.is_open())
	{
		fout << contacts_count << endl;
		for (int i = 0; i < contacts_count; i++)
		{
			fout << contacts_list[i].get_first_name()
				<< "," << contacts_list[i].get_last_name()
				<< "," << contacts_list[i].get_mobile_number()
				<< "," << contacts_list[i].get_email_address() << endl;
			fout << contacts_list[i].get_address()->get_house()
				<< "," << contacts_list[i].get_address()->get_street()
				<< "," << contacts_list[i].get_address()->get_city()
				<< "," << contacts_list[i].get_address()->get_country() << endl;
		}
	}
	fout.close();
	/*
	 *	In this function you will store all the contacts to a file
	 *	On first line store contacts_count
	 *	On next lines store contacts in the following format:
	 *       2 lines for each contact
	 *       On oneline write contact attributes(except address) in comma separated format. On second line
	 *	store address atributes in the same format
	 *	first_name,last_name,mobile_number,email_address
	 *	house,street,city,country
	 *	Close the file
	 */
}

Contact* ContactsBook::copy_contact_list(Contact* contact_list, int size_of_list)
{
	Contact* copied_contact_list = new Contact[size_of_list];
	for (int i = 0; i < size_of_list; i++)
	{
		copied_contact_list[i] = *contacts_list[i].copy_contact();
	}
	return copied_contact_list;
}

ContactsBook::~ContactsBook() {
	delete[] contacts_list;
}

void ContactsBook::print_contacts_unsorted()
{
	Contact* copied_contacts_list = copy_contact_list(contacts_list, contacts_count);
	for (int i = 0; i < contacts_count; i++)
	{
		cout << this->contacts_list[i];
		cout << setw(86) << setfill('-') << "-" << endl;
	}
}

void ContactsBook::view_contact(int index)
{
	if (index >= 0 && index < contacts_count)
	{
		cout << "\nContact Details:\n"
			<< "First Name: " << contacts_list[index].get_first_name()
			<< "\nLast Name: " << contacts_list[index].get_last_name()
			<< "\nMobile Number: " << contacts_list[index].get_mobile_number()
			<< "\nEmail Address: " << contacts_list[index].get_email_address()
			<< "\nHouse: " << contacts_list[index].get_address()->get_house()
			<< "\nStreet: " << contacts_list[index].get_address()->get_street()
			<< "\nCity: " << contacts_list[index].get_address()->get_city()
			<< "\nCountry: " << contacts_list[index].get_address()->get_country() << endl;
	}
	else
	{
		cout << "Invalid index." << endl;
	}
}

void ContactsBook::update_contact(int index)
{
	if (index >= 0 && index < contacts_count)
	{
		cout << "Updating Contact: " << endl;
		cout << contacts_list[index] << endl;

		// Prompt the user to input new details
		cout << "Enter new details (or leave blank to keep existing):" << endl;
		Contact temp;
		cin >> temp; // Assume operator>> is properly implemented for Contact

		// Update the contact with the new details
		if (!temp.get_first_name().empty())
			contacts_list[index].set_first_name(temp.get_first_name());
		if (!temp.get_last_name().empty())
			contacts_list[index].set_last_name(temp.get_last_name());
		if (!temp.get_mobile_number().empty())
			contacts_list[index].set_mobile_number(temp.get_mobile_number());
		if (!temp.get_email_address().empty())
			contacts_list[index].set_email_address(temp.get_email_address());
		if (temp.get_address() != nullptr)
			*contacts_list[index].get_address() = *temp.get_address();

		cout << "Contact updated successfully." << endl;
	}
	else
	{
		cout << "Invalid index." << endl;
	}
}

void ContactsBook::delete_contact(int index)
{
	if (index >= 0 && index < contacts_count)
	{
		cout << "Deleting Contact: " << endl;
		cout << contacts_list[index] << endl;

		// Confirm with the user
		char choice;
		cout << "Are you sure you want to delete this contact? (y/n): ";
		cin >> choice;
		choice = tolower(choice);
		if (choice == 'y')
		{
			for (int i = index; i < contacts_count - 1; i++)
			{
				contacts_list[i] = contacts_list[i + 1];
			}
			contacts_count--;
			cout << "Contact deleted successfully." << endl;

		}
		else
		{
			cout << "Deletion cancelled." << endl;
		}
	}
	else
	{
		cout << "Invalid index." << endl;
	}
}

void ContactsBook::managing_contacts()
{

	cout << endl;
	Contact temp_contact = this->not_advanced_search();
	Contact check;
	if (temp_contact.equals(check))
		return;
	int choice;
	int id = temp_contact.get_id();
	int idx = this->find_index_by_id(id);
	cout << "\nWhat operation you want to perform:\n"
		<< "1.Update Contact.\n"
		<< "2.Delete Contact.\n"
		<< "3.View Contact.\n"
		<< "4.Exit function.\n";
	cin >> choice;
	cin.ignore();
	if (choice == 1)
	{
		this->update_contact(idx);

	}
	else if (choice == 2)
	{
		this->delete_contact(idx);
	}
	else if (choice == 3)
	{
		this->view_contact(idx);
	}
	else if (choice == 4)
	{
		return;
	}
	else
		cout << "INCORRECT INPUT\n";

}

void ContactsBook::view_search_history()
{
	HistoryObject* temp = search_history.get_search_history();
	for (int i = 0; i < search_history.get_size(); i++)
	{
		cout << temp[i];

	}
}

int ContactsBook::find_index_by_id(int id)
{
	bool located = false;
	int idx = 0;
	for (int i = 0; i < contacts_count; i++)
	{
		if (this->contacts_list[i].get_id() == id)
		{
			idx = i;
			located = true;
		}
	}
	if (!located)
	{
		cout << "Index not found.\n";
		return -1;
	}
	return idx;
}

Contact* ContactsBook::search_contact_by_id(int id)
{
	string search = "ID: " + to_string(id) + "  (Search by ID)";
	this->search_history.add_search_history(search);
	int idx = this->find_index_by_id(id);
	if (idx == -1)
	{
		return Contact().copy_contact();
	}
	return contacts_list[idx].copy_contact();
}

bool ContactsBook::contains_keyword(Contact& obj, const string& srch_strng)
{
	size_t srch_idx = 0;
	string combined_string = obj.get_first_name() + " " + obj.get_last_name() + " " + obj.get_mobile_number() + " " + obj.get_email_address() + " " + obj.get_address()->get_house() + " " + obj.get_address()->get_street() + " " + obj.get_address()->get_city() + " " + obj.get_address()->get_country();

	// Iterate through each character of the combined attributes
	for (char c : combined_string) {
		// If the current character matches the current character of the search string
		if (c == srch_strng[srch_idx]) {
			++srch_idx; // Move to the next character in the search string
			if (srch_idx == srch_strng.size()) {
				// If all characters of the search string are found in order, return true
				return true;
			}
		}
	}
	return false; // If not all characters of the search string are found in order, return false
}

bool ContactsBook::contains_match(Contact& obj, string& srch_strng)
{

	return obj.get_first_name().find(srch_strng) != string::npos ||
		obj.get_last_name().find(srch_strng) != string::npos ||
		obj.get_mobile_number().find(srch_strng) != string::npos ||
		obj.get_email_address().find(srch_strng) != string::npos ||
		obj.get_address()->get_house().find(srch_strng) != string::npos ||
		obj.get_address()->get_street().find(srch_strng) != string::npos ||
		obj.get_address()->get_city().find(srch_strng) != string::npos ||
		obj.get_address()->get_country().find(srch_strng) != string::npos;
}
//string
void ContactsBook::search_contacts_by_string(string& srch_strng)
{
	string search = srch_strng + " (Search by string)";
	this->search_history.add_search_history(search);
	bool located = false;
	for (int i = 0; i < contacts_count; i++)
	{
		Contact& contact = contacts_list[i];

		if (contains_match(contact, srch_strng))
		{
			if (!located)
			{
				cout << "Contacts matching the search string:" << endl;
				located = true;
			}
			cout << contact;
			cout << setw(86) << setfill('-') << "-" << endl;

		}
	}
	if (!located)
	{
		cout << "No contacts found matching the search string." << endl;
	}
}
//character
void ContactsBook::search_contacts_by_keyword(string& srch_strng)
{
	string search = srch_strng + " (Search by character)";
	this->search_history.add_search_history(search);
	bool located = false;
	for (int i = 0; i < contacts_count; i++) {
		Contact& contact = contacts_list[i];

		if (contains_keyword(contact, srch_strng)) {
			if (!located) {
				cout << "Contacts matching the search string:" << endl;
				located = true;
			}
			cout << contact;
			cout << setw(86) << setfill('-') << "-" << endl;


		}
	}
	if (!located) {
		cout << "No contacts located matching the search string." << endl;
	}
}

void ContactsBook::advanced_search()
{
	int advanced_choice;
	cout << setw(86) << setfill('-') << "-" << endl;
	cout << "\nADVANCED SEARCH\n";
	cout << "Choose from the following: "
		<< "\n1.search by string."
		<< "\n2.search by characters."
		<< "\nEnter your choice: ";
	while (!(cin >> advanced_choice))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "INVALID CHOICE"
			<< "\nEnter valid choice: ";
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	if (advanced_choice >= 1 && advanced_choice <= 2)
	{
		if (advanced_choice == 1 || advanced_choice == 2)
		{
			string query;
			cout << "Enter your Query: ";
			getline(cin, query);
			if (advanced_choice == 1)
			{
				this->search_contacts_by_string(query);
			}
			else
			{
				this->search_contacts_by_keyword(query);
			}
		}
	}
	else
		cout << "INVALID CHOICE.\n";

}

Contact ContactsBook::not_advanced_search()
{
	Contact temp_contact;
	int choice;
	cout << setw(86) << setfill('-') << "-" << endl;
	cout << "\nHow do you want to search the contacts: "
		<< "\n1.By Name."
		<< "\n2.By Phone."
		<< "\n3.By Address."
		<< "\n4.By ID."
		<< "\n5.Exit to Edit the function."
		<< "\nEnter your choice: ";
	while (!(cin >> choice))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "INVALID CHOICE"
			<< "\nEnter valid choice: ";
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	if (choice >= 1 && choice <= 5)
	{
		if (choice == 1)
		{
			string f_name, l_name;
			cout << "Enter first name: ";
			getline(cin, f_name);
			cout << "Enter last name: ";
			getline(cin, l_name);
			temp_contact = *this->search_contact(f_name, l_name);
			if (temp_contact.equals(Contact()))
				return temp_contact;
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;

		}
		else if (choice == 2)
		{
			string p_num;
			cout << "Enter mobile number: ";
			getline(cin, p_num);
			temp_contact = *this->search_contact(p_num);
			if (temp_contact.equals(Contact()))
				return temp_contact;
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;

		}
		else if (choice == 3)
		{
			Address temp_address;
			cin >> temp_address;
			temp_contact = *this->search_contact(temp_address);
			if (temp_contact.equals(Contact()))
				return temp_contact;
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;

		}
		else if (choice == 4)
		{
			int id;
			cout << "Enter Contact ID: ";
			while (!(cin >> id))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "INVALID ID"
					<< "\nEnter an Valid ID: ";
			}
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			temp_contact = *this->search_contact_by_id(id);
			if (temp_contact.equals(Contact()))
				return temp_contact;
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;


		}
		else if (choice == 5)
		{
			return Contact();
		}

	}
	char ans;
	cout << "Are you sure you want to edit this contact(y/n): ";
	cin >> ans;
	ans = tolower(ans);
	if (ans == 'y')
		return temp_contact;
	else
	{
		cout << "Edit Cancelled.\n";
		return Contact();
	}
}

void ContactsBook::complete_search()
{
	int choice = 0;
	cout << setw(86) << setfill('-') << "-" << endl;
	cout << "\nHow do you want to search the contacts: "
		<< "\n1.By Name."
		<< "\n2.By Phone."
		<< "\n3.By Address."
		<< "\n4.By ID."
		<< "\n5.Advanced Search."
		<< "\n6.Exit."
		<< "\nEnter your choice: ";
	while (!(cin >> choice))
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "INVALID INPUT"
			<< "\nEnter an Integer: ";
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	if (choice >= 1 && choice <= 6)
	{
		if (choice == 1)
		{
			string f_name, l_name;
			cout << "Enter first name: ";
			getline(cin, f_name);
			cout << "Enter last name: ";
			getline(cin, l_name);
			Contact temp_contact = *this->search_contact(f_name, l_name);
			if (temp_contact.equals(Contact()))
			{
				return;
			}
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;
		}
		else if (choice == 2)
		{
			string p_num;
			cout << "Enter mobile number: ";
			getline(cin, p_num);
			Contact temp_contact = *this->search_contact(p_num);
			if (temp_contact.equals(Contact()))
			{
				return;
			}
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;
		}
		else if (choice == 3)
		{
			Address temp_address;
			cin >> temp_address;
			Contact temp_contact = *this->search_contact(temp_address);
			if (temp_contact.equals(Contact()))
			{
				return;
			}
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;
		}
		else if (choice == 4)
		{
			int id;
			cout << "Enter Contact ID: ";
			while (!(cin >> id))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "INVALID ID"
					<< "\nEnter an Valid ID: ";
			}
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			Contact temp_contact = *this->search_contact_by_id(id);
			if (temp_contact.equals(Contact()))
			{
				return;
			}
			cout << temp_contact;
			cout << setw(86) << setfill('-') << "-" << endl;
		}
		else if (choice == 5)
		{
			this->advanced_search();
		}
		else
		{
			cout << "Exiting Function.\n";
			return;
		}
	}
}

Contact ContactsBook::get_contact(int id) {
	for (int i = 0; i < contacts_count; i++) {
		if (contacts_list[i].get_id() == id) {
			return contacts_list[i];
		}
	}
	// If no contact with the specific ID is found, return an empty contact object
	return Contact();
}


//////////////////////////////////////////////////////HISTORY-OBJECT////////////////////////////////////////////////////////////

HistoryObject::HistoryObject(const string& search_str)
	: search_string(search_str)
{
	timestamp = time(nullptr);
}

const string& HistoryObject::get_search_string() const
{
	return search_string;
}

time_t HistoryObject::get_timestamp() const
{
	return timestamp;
}

ostream& operator<<(ostream& out, HistoryObject& obj)
{
	char time[32];
	ctime_s(time, sizeof(time), &obj.timestamp);
	out << obj.get_search_string() << endl
		<< "Time: " << time;
	out << setw(86) << setfill('-') << "-" << endl;
	return out;
}

void HistoryObject::output_time()
{
	char time[32];
	ctime_s(time, sizeof(time), &timestamp);
	cout << "Time: " << time;
}
//////////////////////////////////////////////////////////////////search-history////////////////////////////////////////////////////////////////////////

SearchHistory::SearchHistory(int capacity)
{
	this->size = 0;
	this->list_capacity = capacity;
	this->history_list = new HistoryObject[list_capacity];
}
void SearchHistory::add_search_history(const string& search_str)
{
	if (size == list_capacity)
		resize();
	HistoryObject srch_history(search_str);
	history_list[size++] = srch_history;
	this->save_to_file("search_record.txt");
}

HistoryObject* SearchHistory::get_search_history()
{
	return history_list;
}

void SearchHistory::resize()
{
	HistoryObject* resized_history_list = new HistoryObject[list_capacity * 2];
	for (int i = 0; i < size; i++)
	{
		resized_history_list[i] = history_list[i];
	}
	delete[] history_list;
	history_list = resized_history_list;
	list_capacity *= 2;
}

void SearchHistory::save_to_file(string file_name)
{
	ofstream fout;
	fout.open(file_name, ios::app);
	if (fout.is_open())
	{
		for (int i = 0; i < this->get_size(); i++)
		{
			fout << this->history_list[i];
			fout << setw(86) << setfill('-') << "-" << endl;
		}
	}
}

int SearchHistory::get_size()
{
	return this->size;
}










