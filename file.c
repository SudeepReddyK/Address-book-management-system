#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
  FILE *fptr=fopen("source.txt","w");
    if(fptr==NULL)
    {
        printf("Error");
        return;
    }
    fprintf(fptr,"#%d\n",addressBook->contactCount);
    

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr,"%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
 FILE *fptr=fopen("source.txt","r");
    if(fptr==NULL)
    {
        printf("Error");
        return;
    }
    fscanf(fptr,"#%d\n",&addressBook->contactCount);
    

    for (int i = 0; i < addressBook->contactCount; i++) {
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }   
    fclose(fptr);
}
