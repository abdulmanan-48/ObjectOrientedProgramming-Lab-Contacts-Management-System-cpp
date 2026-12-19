#include "Group.h"
#include "Group.h"

group::group() {}

int group::grp_id_generator = 1;
group::group(string n, int x) {
	name = n;
	group_size = x;
	grp_contact_count = 0;
	group_id = grp_id_generator++;
	group_contacts = new Contact[group_size];
}

void group::resize_list() {
	int new_size = group_size * 2;
	Contact* temp = new Contact[new_size];
	for (int i = 0; i < grp_contact_count; i++) {
		temp[i] = group_contacts[i];
	}
	delete[] group_contacts;
	group_size = new_size;
	group_contacts = temp;
}

bool group::full() {
	return (grp_contact_count == group_size);
}

void group::add_contact(const Contact& contact) {
	if (full()) {
		resize_list();
	}
	group_contacts[grp_contact_count++] = contact;
}

void group::display_group_info() {
	cout << "Group Name: " << name << endl;
	cout << "Group Id: " << group_id << endl;
}

void group::display_group_contacts() {
	cout << "Total group members: " << grp_contact_count << endl;
	for (int i = 0; i < grp_contact_count; i++) {
		cout << "*************** Group Member " << i + 1 << " *****************\n";
		cout << "ID: " << i + 1 << endl;
		cout << group_contacts[i].get_first_name() << "  " << group_contacts[i].get_last_name() << "  "
			<< group_contacts[i].get_mobile_number() << "  " << group_contacts[i].get_email_address() << endl;
		cout << group_contacts[i].get_address();
		cout << endl;
	}
}

void group::delete_contact(int x) {
	if (x < 1 || x > grp_contact_count) {
		cout << "Invalid contact ID." << endl;
		return;
	}
	for (int i = x - 1; i < grp_contact_count - 1; i++) {
		group_contacts[i] = group_contacts[i + 1];
	}
	grp_contact_count--;
	cout << "Contact id: " << x << " deleted from group " << name << endl;
}