#include "addressbook.h"
int main(){
	struct AddressBook addressBook;
        pull_file_data(&addressBook,"database.csv");
	 for(int i=0;i<100;i++){
                         addressBook.index_record[i]=0;
                }

	int opt;
	do{
        printf("Addressbook Book Menu:\n");
	printf("1.Add/Create Contact\n2.Search Contact\n3.Edit Contact\n4.Delete Contact\n5.List all Contacts\n6.exit\n");
	printf("Enter your choice:");
	scanf("%d",&opt);
	switch(opt){
		case 1:
			add_contact(&addressBook);
			break;
		case 2:
			search_contact(&addressBook);
			break;
		case 3:
			edit_contact(&addressBook);
                        break;
		case 4:
			delete_contact(&addressBook);
                        break;
		case 5:
			list_contact(&addressBook);
                        break;
		case 6:
			push_data_to_file(&addressBook,"database.csv");
			printf("Saving and Exiting!\n");
			break;
		default:
			printf("Invalid choice!\n");
	}
	}while(opt!=6);

}
