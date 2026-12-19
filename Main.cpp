#include"ContactsBook.h"
#include"Group.h"
#include"Group_List.h"

int main()
{
	int no_of_contacts = 0;
	int main_choice = 0;
	int group_choice = 0;
	int group_menu_choice = 0;
	int sub_group_choice = 0;
	int group_range = 0;
	Group_list* new_group = nullptr;
	string join, group_name;
	group* group_obj = nullptr;
	bool check = false;
	bool validate_input = false;
	cout << "|" << setw(63) << setfill('|') << "WELLCOME TO ADVANCED CONTACT BOOK" << setw(30) << setfill('|') << "|" << endl;
	cout << "\n" << setw(100) << setfill('-') << "-" << endl;
	while (!validate_input) {
		cout << "\nEnter Number Of Contacts You Want to Add: ";
		if (!(cin >> no_of_contacts))
		{
			cout << "Invalid input!!" << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		else
		{
			validate_input = true;
		}
	}
	cin.ignore();
	ContactsBook Cb1(no_of_contacts);
	do
	{
		cout << setw(60) << setfill(' ') << "Choose one of the following:";
		cout << "\n1.Search Contacts."
			<< "\n2.Advanced Search."
			<< "\n3.Manage Contacts"
			<< "\n4.Search History"
			<< "\n5.Add Contact."
			<< "\n6.View Contacts Sorted."
			<< "\n7.View Contacts Unsorted."
			<< "\n8.Merge Duplicates."
			<< "\n9.Load from File."
			<< "\n10.Save to File."
			<< "\n11.Group Menu."
			<< "\n12.Exit."
			<< "\n" << setw(100) << setfill('-') << "-" << endl;
		validate_input = false;
		while (!validate_input)
		{
			cout << "Enter your choice: ";
			if (!(cin >> main_choice) || main_choice < 1 || main_choice > 12)
			{
				cout << "Invalid input!!." << endl;
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
			}
			else
			{
				validate_input = true;
			}
		}
		cin.ignore();
		if (main_choice == 1)
		{
			Cb1.complete_search();
		}
		else if (main_choice == 2)
		{
			Cb1.advanced_search();
		}
		else if (main_choice == 3)
		{
			Cb1.managing_contacts();
		}
		else if (main_choice == 4)
		{
			Cb1.view_search_history();
		}
		else if (main_choice == 5)
		{
			Contact temp;
			cin >> temp;
			Cb1.add_contact(temp);
		}
		else if (main_choice == 6)
		{

			string sort_choice;
			cout << "How do you want to sort the contacts by first name of last name: ";
			getline(cin, sort_choice);
			for (int i = 0; i < sort_choice.length(); i++)
			{
				sort_choice[i] = tolower(sort_choice[i]);
			}
			if (sort_choice == "first name")
			{
				Cb1.print_contacts_sorted(sort_choice);

			}
			else if (sort_choice == "last name")
			{
				Cb1.print_contacts_sorted(sort_choice);

			}
		}
		else if (main_choice == 7)
		{
			Cb1.print_contacts_unsorted();
		}
		else if (main_choice == 8)
		{
			Cb1.merge_duplicates();
		}
		else if (main_choice == 9)
		{
			string file_name;
			cout << "From which file do you want to load contacts: ";
			getline(cin, file_name);
			Cb1.load_from_file(file_name);
		}
		else if (main_choice == 10)
		{
			string file_name;
			cout << "To which file do you want to save contacts: ";
			getline(cin, file_name);
			Cb1.save_to_file(file_name);
		}
		else if (main_choice == 11)
		{
			if (!check)
			{
				cin.ignore();
				cout << "Enter Number of Groups you want to create: ";
				validate_input = false;
				while (!validate_input) {
					cout << "Enter your choice: ";
					if (!(cin >> group_choice)) {
						cout << "Invalid input!! Please enter 1 or 2." << endl;
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
					}
					else {
						validate_input = true;
					}
				}
				check = true;
			}
			new_group = new Group_list(group_choice);
			while (group_menu_choice != 3) {
				cout << "1.Add New Group" << endl;
				cout << "2.Manage Groups" << endl;
				cout << "3.Exit" << endl;
				validate_input = false;
				while (!validate_input) {
					cout << "Enter your choice: ";
					if (!(cin >> group_menu_choice) || group_menu_choice < 1 || group_menu_choice > 3) {
						cout << "Invalid input!! Please enter 1 or 2." << endl;
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
					}
					else {
						validate_input = true;
					}
				}

				if (group_menu_choice == 1) {
					cout << "Enter Group Name: ";
					cin >> group_name;
					cout << "Enter Range of Contacts:";
					cin >> group_range;
					group_obj = new group(group_name, group_range);
					new_group->add_group(*group_obj);
					new_group->write_to_file("groups_out.txt");
				}
				else if (group_menu_choice == 2) {
					new_group->display_groups();
					cout << "Select Group You Want to manage: ";
					cin >> sub_group_choice;
					new_group->manage_group(sub_group_choice, Cb1);
				}
			}


		}
		else
		{
			cout << "Exiting the program.....\n";
			break;
		}
	} while (main_choice != 12);


	return 0;
}