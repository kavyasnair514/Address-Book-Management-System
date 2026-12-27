#include "addressbook.h"
int search_flag;
void pull_file_data(struct AddressBook *addressBook,char *filename){
	FILE *fp=fopen(filename,"r");
	if(fp==NULL){
		printf("File is empty\n");
		return;
	}
	char name[30],mobile[20],email[20];
	addressBook->contactCount=0;
	while(fscanf(fp,"%[^,],%[^,],%[^\n]\n",name,mobile,email)==3){
		strcpy(addressBook->contacts[addressBook->contactCount].name,name);
		strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
		strcpy(addressBook->contacts[addressBook->contactCount].email,email);
		addressBook->contactCount++;
	}
	fclose(fp);


		
}
void add_contact(struct AddressBook * addressBook){
label1:printf("Enter the name : ");
	scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].name);
	int rest=name_verify(addressBook,addressBook->contacts[addressBook->contactCount].name);
	if(!rest){
                goto label1;
        }
label2:printf("Enter the mobile number : ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].phone);
	int ret=mobile_verify(addressBook,addressBook->contacts[addressBook->contactCount].phone);
	if(!ret){
		goto label2;
	}
label3:printf("Enter the Email : ");
        scanf(" %[^\n]",addressBook->contacts[addressBook->contactCount].email);
	int res=gmail_verify(addressBook,addressBook->contacts[addressBook->contactCount].email);
        if(!res){
		goto label3;
        }
	addressBook->contactCount++;


}
void push_data_to_file(struct AddressBook *addressBook,char *filename){
	FILE *fp=fopen(filename,"w");
	for(int i=0;i<addressBook->contactCount;i++){
		fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
	}
	fclose(fp);
}
void search_contact(struct AddressBook * addressBook){
	printf("1.search by name\n2.search by mobile number\n3.search by gmail\n");
	int opt;
	printf("Enter your choice:");
	scanf("%d",&opt);
	switch(opt){
		case 1:
			char name[30];
			printf("Enter the name:");
			scanf(" %[^\n]",name);
			search_by_name(addressBook,name);
			break;
		case 2:
			char mobile[30];
                        printf("Enter the mobile number:");
                        scanf(" %[^\n]",mobile);
                        search_by_phone(addressBook,mobile);
			break;
		case 3:

                        char gmail[30];
                        printf("Enter the gmail:");
                        scanf(" %[^\n]",gmail);
                        search_by_gmail(addressBook,gmail);
			break;
		default:
			printf("Invalid choice\n");
			return;
	}
	int S_no=1;
	for(int i=0;i<addressBook->contactCount;i++){
		if(addressBook->index_record[i]==1){
			printf("%d.%s,%s,%s\n",S_no++,addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
		}
	}
	if(S_no==1){
		printf("Contact not found\n");
	}
	if(!search_flag){
		for(int i=0;i<100;i++){
			 addressBook->index_record[i]=0;
		}
	}
}
void search_by_name(struct AddressBook *addressBook,char name[]){
	for(int i=0;i<addressBook->contactCount;i++){
		if((strcmp(addressBook->contacts[i].name,name))==0){
			addressBook->index_record[i]=1;
		}
	}


}
void search_by_phone(struct AddressBook *addressBook,char phone[]){
	for(int i=0;i<addressBook->contactCount;i++){
                if((strcmp(addressBook->contacts[i].phone,phone))==0){
                        addressBook->index_record[i]=1;
                }
        }
}
void search_by_gmail(struct AddressBook *addressBook,char gmail[]){
	for(int i=0;i<addressBook->contactCount;i++){
                if((strcmp(addressBook->contacts[i].email,gmail))==0){
                        addressBook->index_record[i]=1;
                }
        }
}
void edit_contact(struct AddressBook * addressBook){
	search_flag=1;
label5:search_contact(addressBook);
	int ispresent=0;
         for(int i=0;i<addressBook->contactCount;i++){
                if( addressBook->index_record[i]==1){
                        ispresent=1;
                }
         }
         if(!ispresent){
                 goto label5;
         }
label1:int s_no,found=0,flag=0;
        printf("enter one s.no contact:");
        scanf("%d",&s_no);
        for(int i=0;i<addressBook->contactCount;i++){
                if( addressBook->index_record[i]==1){
                        found++;
                        if(found==s_no){
				 printf("selected contact:\n");
                                 printf("%d.%s,%s,%s\n",1,addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
				 break;
                        }
		
                }
        }
	if(s_no!=found){
                printf("Invalid choice!\n");
                goto label1;
        }
	int opt;
	do{
	printf("Editing Menu\n");
	printf("1.Edit name\n2.Edit mobile number\n3.Edit email\n4.Exit\n");
	printf("Enter your choice:");
	scanf(" %d",&opt);
	switch(opt){
		case 1:char name[50];
                label2:printf("Enter the new name:");
		       scanf(" %[^\n]",name);
		       int rest=name_verify(addressBook,name);
                       if(!rest){
                               goto label2;
                       }

		       for(int i=0;i<addressBook->contactCount;i++){
			       if( addressBook->index_record[i]==1){
				       flag++;
				       if(flag==s_no){
					       strcpy(addressBook->contacts[i].name,name);
				       }
			       }
		       }
		       break;



		case 2:char phone[50];
                label3:printf("Enter the new mobile number:");
                       scanf(" %[^\n]",phone);
		       int ret=mobile_verify(addressBook,phone);
		       if(!ret){ 
                               goto label3;
		       }
                       flag=0;
                       for(int i=0;i<addressBook->contactCount;i++){
                               if( addressBook->index_record[i]==1){
                                       flag++;
                                       if(flag==s_no){
                                               strcpy(addressBook->contacts[i].phone,phone);
                                       }
                               }
                       }
                       break;
		case 3: 
		       char email[50];
                label4:printf("Enter the new email:");
                       scanf(" %[^\n]",email);
                       int res=gmail_verify(addressBook,email);
                       if(!res){
                               goto label4;
                       }
		       flag=0;

                       for(int i=0;i<addressBook->contactCount;i++){
                               if( addressBook->index_record[i]==1){
                                       flag++;
                                       if(flag==s_no){
                                               strcpy(addressBook->contacts[i].email,email);
                                       }
                               }
                       }
                       break;
		case 4:
		       search_flag=0;
		       for(int i=0;i<100;i++){
                         addressBook->index_record[i]=0;
                }
		       printf("Exiting!\n");
		       break;
		default:printf("Invalid choice!\n");
		
	}
	}while(opt!=4);

}
void delete_contact(struct AddressBook * addressBook){
	search_flag=1;
label2: search_contact(addressBook);
	int ispresent=0;
	 for(int i=0;i<addressBook->contactCount;i++){
                if( addressBook->index_record[i]==1){
			ispresent=1;
		}
	 }
	 if(!ispresent){ 
		 goto label2;
	 }
		 

label1:int s_no,flag=0,found=0;
        printf("enter one s.no contact:");
        scanf(" %d",&s_no);
	for(int i=0;i<addressBook->contactCount;i++){
                if( addressBook->index_record[i]==1){
                        found++;
                        if(found==s_no){
				 printf("selected contact:\n");
				 printf("%d.%s,%s,%s\n",1,addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
				 break;
			}
		}
	}
	if(s_no!=found){
                printf("Invalid choice!\n");
                goto label1;
        }

	char ch;
	printf("Do you want to delete the data (Y/N): ");
	scanf(" %c",&ch);
        if(ch=='Y'){
		for(int i=0;i<addressBook->contactCount;i++){
			if( addressBook->index_record[i]==1){
				flag++;
			        if(flag==s_no){
					addressBook->contactCount--;
					for(int j=i;j<addressBook->contactCount;j++){
						strcpy(addressBook->contacts[j].name,addressBook->contacts[j+1].name);
                                                strcpy(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone);
                                                strcpy(addressBook->contacts[j].email,addressBook->contacts[j+1].email);
					}
				}
			}
		}
	        search_flag=0;
	        printf("Data deleted successfully\n");
	}
	else{
		 search_flag=0;
		 for(int i=0;i<100;i++){
                         addressBook->index_record[i]=0;
                }
                 printf("Deletion cancelled\n");
	}

}
void list_contact(struct AddressBook * addressBook){
	int sl_no=1;
	for(int i=0;i<addressBook->contactCount;i++){
		 printf("%d.%s,%s,%s\n",sl_no++,addressBook->contacts[i].name,
                                addressBook->contacts[i].phone,
                                addressBook->contacts[i].email);
	}
}
int mobile_verify(struct AddressBook *addressBook,char mobile[]){
	int i=0;
	if(strlen(mobile)!=10){
		printf("Invalid! Phone number must contain exactly 10 digits\n"); 
		return 0;
	}
	else if(!(mobile[i]>='6' && mobile[i]<='9')){
		printf("Invalid! First digit must be between 6 and 9\n");
		return 0;
	}
	else{
		 for(int i=0;mobile[i]!='\0';i++){
                        if(!(mobile[i]>='0'&& mobile[i]<='9')){
                                printf("Invalid! Phone number must contain only digits\n");
                                return 0;
                        }
                }
	}
	int ret;
	for(int i=0;i<addressBook->contactCount;i++){
                         if((ret=strcmp(addressBook->contacts[i].phone,mobile))==0){
				 printf("Invalid! Phone number already exists\n");
                                 return 0;
                                 }
                }

	return 1;
}
int gmail_verify(struct AddressBook *addressBook,char gmail[]){
	int ret,at_cnt=0,dot_cnt=0,at_pos,dot_pos;
	int len=strlen(gmail);
	for(int i=0;gmail[i]!='\0';i++){
                 if(gmail[i]=='@'){
			 at_cnt++;
			 at_pos=i;
		 }
		 if(gmail[i]=='.')
			 dot_cnt++;
	}
	if(len<=10){
		printf("Invalid! Gmail must contain at least 11 characters\n");

		 return 0;
	 }
	else if(at_cnt==0){
		printf("Invalid! Email must contain exactly one @ symbol\n");
		return 0;
	}
	else if(dot_cnt==0){
                printf("Invalid! Email must contain exactly one . symbol\n");
                return 0;
        }
	else if(at_cnt>1){
                printf("Invalid! Multiple @ symbols are not allowed\n");
                return 0;
        }
	 else if((ret=strcmp(gmail+len-10,"@gmail.com"))!=0){
		 printf("Invalid! domain missing or extra characters after domain\n");
		 return 0;
	 }
	else{
		for(int i=0;gmail[i]!='\0';i++){
			if(!((gmail[i] >= 'a' && gmail[i] <= 'z') || (gmail[i] >= 'A' && gmail[i] <= 'Z') || (gmail[i] >= '0' && gmail[i] <= '9') || gmail[i] == '@' || gmail[i] == '.')){
					printf("Invalid symbol in gmail\n");
					return 0;
			}
		}
	}
	 for(int i=0;gmail[i]!='\0';i++){
                 if(gmail[i]=='.'){
                         dot_pos=i;
                         if(dot_pos<at_pos){
				 printf("Invalid! The . (dot) must appear after @, not before\n");
				 return 0;
			 }
		 }
	 }

			

	
        for(int i=0;i<addressBook->contactCount;i++){
		if((ret=strcmp(addressBook->contacts[i].email,gmail))==0){
			printf("Invalid! Gmail already exists\n");
			return 0;
		}
	}
		
		

	 return 1;


}
int name_verify(struct AddressBook *addressBook,char name[]){
	if(strlen(name)<4){
		printf("Invalid! Name must contain at least 4 characters\n");
		return 0;
	}
	else{
		for(int i=0;name[i]!='\0';i++){
			if(!((name[i]>='A'&&name[i]<='Z') || (name[i]>='a'&&name[i]<='z'))){
				printf("Invalid! Name should contain only alphabets\n"); 
				return 0;
			}
		}
	}
	return 1;

}
