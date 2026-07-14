#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// function to validate the names.
int validname(char name[])
{
    int size = strlen(name);
    int flag=0;
    if(size <= 50)
    {
        for(int i=0 ; i<size ; i++)
        {
            if ((name[i]>='A' && name[i]<='Z') || (name[i]>='a' && name[i]<='z') || (name[i]==' '))
            {
                continue;
            }
            else{
                printf("Sorry!, Invalid Name try again\n");
                flag = 1;
                return 0;
            }
        }
        if(flag == 0)
        {
            return 1;
        }
    }
}

// Function to validate the phone number and check whether phone number is unique or not.
int validphone(AddressBook *addressBook,char phone[])
{
    int size = strlen(phone);
    int flagnumber = 0,flag = 0;
    if(size == 10)
    {
        for(int i=0;i<10;i++)
        {
            if((phone[i] >= '0' && phone[i] <= '9'))
            {
                continue;
            }
            else{
                printf("Sorry!, Invalid phone number try again\n");
                flagnumber = 1;
                return 0;
            }
        }
    }
    else{
        printf("Sorry!, Invalid phone number try again\n");
        return 0;
    }
    for(int i=0; i<addressBook->contactCount ; i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone) == 0)   // check whether phone number is unique or not.
        {
            printf("Sorry!, Phone number should be Unique try again\n");  
            flag = 1;
            return 0;
        }
    }
    if(flagnumber==0 && flag==0)
    {
        return 1;
    }
}

// function to check whether email properly created or not.
int validemail(AddressBook *addressBook,char email[])
{
    int countat= 0;
    int emailflag= 0;
    int flag1= 0,flag2= 0;
    int size= strlen(email);
    
    if((size>10) && (email[0]!='@') && ((email[size-1]=='m' && email[size-2]=='o' && email[size-3]=='c' && email[size-4]=='.' )))
    {
        for(int i=0;i<size;i++)
        {
            if((email[i]>='A' && email[i]<='Z'))    //condition to check whether email contain uppercase letter
            {
                emailflag= 1;
                printf("inValid email: mail should not contain Uppercase letter try again\n");
                return 0;
            }
        }
        for(int j=0;j<size;j++)   // to count the '@' in the newly created email.
        {
            if(email[j] == '@')
            {
                countat++;
            }
        }
        if(emailflag==0 && countat==1)
        {
            flag1=1;
        }
        else{
            printf("invaild email: mail should only single @ in id\n");
            return 0;
        }
    }
    else{
        printf("invaild email: mail id contain .com at last\n");
        return 0;
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(email,addressBook->contacts[i].email)==0)   // check whether email is unique or not.
        {
            flag2= 1;
            printf("Email id should be unique from above list!\n");
            return 0;
        }
    }
    if(flag1==1 && flag2==0)
    {
        return 1;
    }
}
 
// funtion to display or list the contacts of addressBook.
void listContacts(AddressBook *addressBook,int sortCriteria) 
{
    switch(sortCriteria){
        case 1:
            for(int i=0;i<(addressBook->contactCount)-1;i++)
            {
                for(int j=0;j<(addressBook->contactCount)-i-1;j++)
                {
                    if((strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name))>0)
                    {
                        Contact temp;
                        temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            break;
        case 2:
            for(int i=0;i<(addressBook->contactCount)-1;i++)
            {
                for(int j=0;j<(addressBook->contactCount)-i-1;j++)
                {
                    if((strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone))>0)
                    {
                        Contact temp;
                        temp=addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1]=temp;
                    }
                }
            }
            break;
        case 3:
            for(int i=0;i<(addressBook->contactCount)-1;i++)
            {
                for(int j=0;j<(addressBook->contactCount)-i-1;j++)
                {
                    if((strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email))>0)
                    {
                        Contact temp;
                        temp=addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1]=temp;
                    }
                }
            }
            break;
        default:
            printf("invalid sortcritera");
    }
    printf("------------------------------------------------------------\n");
    printf("%-6s%-15s%-15s%-15s\n","Index","Name","Phone number","Email");
    printf("------------------------------------------------------------\n");
    for(int i=0;i<addressBook->contactCount;i++)
    {
    printf("%-6d",i);
    printf("%-15s",addressBook->contacts[i].name);
    printf("%-15s",addressBook->contacts[i].phone);
    printf("%-15s\n",addressBook->contacts[i].email);
    }
    printf("------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

// function to create new contact with validation.
void createContact(AddressBook *addressBook)
{
    // asking user to enter name.
	char name[50]; 
    int result;
    do{
        printf("Enter Name to add :");
        scanf(" %[^\n]",name);
        result=validname(name);
    }while (result==0);
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);

    //asking user to enter new phone number.
    char phone[50]; 
    int result1;
    do{
        printf("Enter Phone number to add :");
        scanf(" %[^\n]",phone);
        result1=validphone(addressBook,phone);
    }while (result1==0);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);

    //asking user to enter new email ID.
    char email[50]; 
    int result2;
    do{
        printf("Enter proper Email ID to add :");
        scanf(" %[^\n]",email);
        result2=validemail(addressBook,email);
    }while (result2==0);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    // Increament the contactCount after adding one more contact.
    addressBook->contactCount++;
    printf("****** %s's Contact added successfully.******",name);
    
}

// function to search the contact by using name or phone number or email ID.
int searchContact(AddressBook *addressBook,int *ptr) 
{
    printf("Select search criteria:\n1. Search by name\n2. Search by phone\n3. Search by email\n");
    printf("Enter the choice: ");
    int choice;
    scanf("%d",&choice);
    switch(choice) {
        case 1:
            char name[20];
            int flag=0;
            printf("Enter name to search :");
            scanf(" %[^\n]",name);
            for(int i=0;i<addressBook->contactCount;i++){
                if(strcmp(addressBook->contacts[i].name,name)==0)
                {
                    printf("Contact Details :\n");
                    printf("1. Index: %d,\n",i);
                    printf("2. Name: %s,\n",addressBook->contacts[i].name);
                    printf("3. Phone number: %s,\n",addressBook->contacts[i].phone);
                    printf("4. Email ID: %s.\n",addressBook->contacts[i].email);
                    flag++;
                    *ptr=i;
                }
            }
            if(flag==0)
            {
                printf("No contact found on this Name.\n");
                return flag;
            }
            else{
                return flag;
            }
            break;
                
        case 2:
            char phone[20];
            int flag1=0;
            printf("Enter phone number to search :");
            scanf(" %[^\n]",phone);
            for(int i=0;i<addressBook->contactCount;i++){
                if((strcmp(phone,addressBook->contacts[i].phone))==0)
                {
                    printf("Contact Details :\n");
                    printf("1. Index: %d,\n",i);
                    printf("2. Name :%s,\n",addressBook->contacts[i].name);
                    printf("3. Phone number :%s,\n",addressBook->contacts[i].phone);
                    printf("4. Email ID: %s.\n",addressBook->contacts[i].email);
                    flag1++;
                    *ptr=i;
                    
                }
            }
            if(flag1==0)
            {
                printf("No contact found on this Phone number.\n");
                return flag1;
            }
            else{
                return flag1;
            }
            break;

        case 3:
            char mail[20];
            int flag2=0;
            printf("Enter email to search :");
            scanf(" %[^\n]",mail);
            for(int i=0;i<addressBook->contactCount;i++){
                if((strcmp(mail,addressBook->contacts[i].email))==0)
                {
                    printf("Contact Details :\n");
                    printf("1. Index: %d,\n",i);
                    printf("2. Name: %s,\n",addressBook->contacts[i].name);
                    printf("3. Phone number: %s,\n",addressBook->contacts[i].phone);
                    printf("4. Email Id: %s.\n",addressBook->contacts[i].email);
                    flag2++;
                    *ptr=i;
                }
            }
            if(flag2==0)
            {
                printf("No contact found on this Email.\n");
                return flag2;
            }
            else{
                return flag2;
            }
            break;
        default :
            printf("Invalid choice!, Please enter proper search choice.\n");
            searchContact(addressBook,ptr);
            break;
        }
}

// function to edit any name or phone number or email ID from existing contacts.
void editContact(AddressBook *addressBook)
{
    int index;
	int res=searchContact(addressBook,&index);
    if(res==0)
    {
        return ;
    }
    else if(res>1) // If two name are same, So we are asking index number to edit the contact.
    {
        printf("Enter any one index from the list : ");
        scanf("%d",&index);
    }
    printf("Select Edit criteria:\n1. edit by name\n2. edit by phone\n3. edit by email\n");
    printf("Enter the choice: ");
    int choice;
    scanf("%d",&choice);
    switch(choice) {
        case 1:
            char name[50]; 
            int result;
            do
            {printf("Enter new name to edit :");
            scanf(" %[^\n]",name);
            result=validname(name);
            }while (result==0);
            strcpy(addressBook->contacts[index].name,name);
            printf("Contact after editing Name :\n");
            printf("1. Name: %s,\n",addressBook->contacts[index].name);
            printf("2. Phone: %s,\n",addressBook->contacts[index].phone);
            printf("3. Email ID: %s.\n",addressBook->contacts[index].email);
            break;
        case 2:
            char phone[20]; 
            int resultp;
            do
            {printf("Enter new phone number to edit :");
            scanf("%s",phone);
            resultp=validphone(addressBook,phone);
            }while (resultp==0);
            strcpy(addressBook->contacts[index].phone,phone);
            printf("Contact after editing Phone number :\n");
            printf("1. Name: %s,\n",addressBook->contacts[index].name);
            printf("2. Phone number: %s,\n",addressBook->contacts[index].phone);
            printf("3. Email ID: %s.\n",addressBook->contacts[index].email);
            break;
        case 3:
            char email[50]; 
            int resulte;
            do
            {printf("Enter new email id  to edit :");
            scanf("%s",email);
            resulte=validemail(addressBook,email);
            }while (resulte==0);
            strcpy(addressBook->contacts[index].email,email);
            printf("Contact after editing Email ID :\n");
            printf("1. Name: %s,\n",addressBook->contacts[index].name);
            printf("2. Phone number: %s,\n",addressBook->contacts[index].phone);
            printf("3. Email ID: %s.\n",addressBook->contacts[index].email);
            break;
        default :
            printf("Invalid choice!, Please enter proper choice");
            break;
    }
}

// function to delete the contact from existing contacts.
void deleteContact(AddressBook *addressBook)
{
    int index=1;
	int res=searchContact(addressBook,&index);
    if(res==0)
    {
        return ;
    }
    else if(res>1) // If two name are same, So we are asking index number to delete the contact.
    {
        printf("Enter any one index from the list : ");
        scanf("%d",&index);
    }
    char buffer[20];
    strcpy(buffer,addressBook->contacts[index].name);
        for(int i=index;i<(addressBook->contactCount)-1;i++)
            {
                strcpy(addressBook->contacts[i].name,addressBook->contacts[i+1].name);
                strcpy(addressBook->contacts[i].phone,addressBook->contacts[i+1].phone);
                strcpy(addressBook->contacts[i].email,addressBook->contacts[i+1].email);
                
                // using structures shifting
                //addressBook->contacts[i] = addressBook->contacts[i + 1];
            }
            // Decrement the contactCount after deleting the contact.
            addressBook->contactCount--;
            printf("******* %s's Contact Deleted successfully*******",buffer);
            return ;
}
