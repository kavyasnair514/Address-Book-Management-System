#ifndef CONTACT_H
#define CONTACT_H
#include<stdio.h>
#include<string.h>
struct Contact
{
	char name[50];
	char phone[15];
	char email[50];
};
struct AddressBook
{
	struct Contact contacts[100];
	int contactCount;
	int index_record[100];
};
void pull_file_data(struct AddressBook *,char *);//1
void push_data_to_file(struct AddressBook *,char *);//11
void add_contact(struct AddressBook * addressBook);//2
void search_contact(struct AddressBook * addressBook);//6
void edit_contact(struct AddressBook * addressBook);//12
void delete_contact(struct AddressBook * addressBook);//10
void list_contact(struct AddressBook * addressBook);//5
int name_verify(struct AddressBook *,char name[]);//4
int mobile_verify(struct AddressBook *,char mobile[]);//3
int gmail_verify(struct AddressBook *,char gmail[]);//4
void search_by_name(struct AddressBook *,char name[]);//7
void search_by_phone(struct AddressBook *,char phone[]);//8
void search_by_gmail(struct AddressBook *,char gmail[]);//9
#endif

