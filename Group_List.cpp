#include "Group_List.h"
#include "Group_List.h"

Group_list::Group_list()
{
	this->grp_list_size = 10;
	this->grps_count = 0;
	this->list_of_grps = nullptr;
}

Group_list::Group_list(int choice) {
	this->grp_list_size = choice;
	this->grps_count = 0;
	this->list_of_grps = new group[choice];
}

Group_list::~Group_list() {
	delete[] list_of_grps;
}

void Group_list::add_group(const group& Group) {
	if (grps_count < grp_list_size) {
		list_of_grps[grps_count++] = Group;
	}
	else 
	{
		cout << "Cannot add more groups. List is full. Resizing the group list." << endl;
		int new_grp_list_size = grp_list_size * 2;
		group* temp = new group[new_grp_list_size];
		for (int i = 0; i < grp_list_size; ++i) {
			temp[i] = list_of_grps[i];
		}
		delete[] list_of_grps;
		list_of_grps = temp;
		grp_list_size = new_grp_list_size;
		list_of_grps[grps_count++] = Group;
	}
}

void Group_list::display_groups() {
	if (grps_count == 0) {
		cout << "No groups to display." << endl;
	}
	else {
		cout << "Groups in the list:" << endl;
		for (int i = 0; i < grps_count; i++) {
			list_of_grps[i].display_group_info();
		}
	}
}

void Group_list::manage_group(int groupID, ContactsBook& contact_book) {
	group* selected_group = nullptr;
	for (int i = 0; i < grps_count; ++i) {
		if (list_of_grps[i].group_id == groupID) {
			selected_group = &list_of_grps[i];
			break;
		}
	}

	if (selected_group != nullptr) {
		int option = 0;
		while (option != 4) 
		{
			cout << "------- Manage Group Menu -------" << endl;
			cout << "1. Show contacts in the group" << endl;
			cout << "2. Add a contact to the group" << endl;
			cout << "3. Remove a contact from the group" << endl;
			cout << "4. Exit" << endl;
			cout << "Enter your choice: ";
			cin >> option;
			switch (option) {
			case 1:
				selected_group->display_group_contacts();
				break;
         case 2:
			{
				int contact_id;
				contact_book.print_contacts_unsorted();
				cout << "Enter the contact ID you want to add to the group: ";
				cin >> contact_id;
				if (contact_id >= 1 && contact_id <= contact_book.total_contacts()) {
					selected_group->add_contact(contact_book.get_contact(contact_id));
					cout << "Contact added to the group." << endl;
					write_to_file("groups_out.txt");
				}
				else {
					cout << "Invalid contact ID." << endl;
				}
				break;
         }
			case 3:
           {
				int contact_id_to_remove;
				cout << "Enter the contact ID you want to remove from the group: ";
				cin >> contact_id_to_remove;
				selected_group->delete_contact(contact_id_to_remove);
				cout << "Contact removed from the group." << endl;
				write_to_file("groups_out.txt");
				break;
         }
			case 4:
				cout << "Exiting manage group menu." << endl;
				break;
			default:
				cout << "Invalid choice, please try again." << endl;
			}
		}
	}
	else {
		cout << "Group with ID " << groupID << " not found." << endl;
	}
}

void Group_list::write_to_file(const string& filename) {
	ofstream file(filename);
	if (file.is_open()) {
		for (int i = 0; i < grps_count; ++i) {
			file << "Group ID: " << list_of_grps[i].group_id << endl;
			file << "Group Name: " << list_of_grps[i].name << endl;
			file << "Number of Contacts: " << list_of_grps[i].grp_contact_count << endl;
			for (int j = 0; j < list_of_grps[i].grp_contact_count; ++j) {
				file << "Contact " << j + 1 << ":" << endl;
				file << "First Name: " << list_of_grps[i].group_contacts[j].get_first_name() << endl;
				file << "Last Name: " << list_of_grps[i].group_contacts[j].get_last_name() << endl;
				file << "Mobile Number: " << list_of_grps[i].group_contacts[j].get_mobile_number() << endl;
				file << "Email Address: " << list_of_grps[i].group_contacts[j].get_email_address() << endl;
				// Add more contact information if needed
				file << endl;
			}
			file << endl;
		}
		file.close();
		cout << "Group information saved to " << filename << endl;
	}
	else {
		cout << "Unable to open file: " << filename << endl;
	}
}