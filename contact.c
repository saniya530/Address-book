#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>
int validateEmail(char email[]);
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
   switch(sortCriteria){
    case 1 : printf("Sorting by name : \n");
             for(int i=0;i<addressBook->contactCount-1;i++)
             {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                    {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j+1];
                        addressBook->contacts[j+1] = temp;
                    }
                }
             }
             printf("Index No Name\t\tPhone\t\tEmail\n");
             for(int i=0;i<addressBook->contactCount;i++)
             {
                printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
             }
             break;
             case 2 : printf("Sorting by phone : \n");
             for(int i=0;i<addressBook->contactCount-1;i++)
             {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                    {
                        Contact temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
             }
             printf("Index No Name\t\tphone\t\tEmail\n");
             for(int i=0;i<addressBook->contactCount;i++)
             {
                printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
             }
             break;
             
             case 3 : printf("Sorting by email : \n");
             for(int i=0;i<addressBook->contactCount-1;i++)
             {
                for(int j=0;j<addressBook->contactCount-i-1;j++)
                {
                    if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                    {
                        Contact temp=addressBook->contacts[j];
                        addressBook->contacts[j]=addressBook->contacts[j+1];
                        addressBook->contacts[j+1]=temp;
                    }
                }
             }
             printf("Index No Name\t\tphone\t\tEmail\n");
             for(int i=0;i<addressBook->contactCount;i++)
             {
                printf("%d\t%s\t%s\t%s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
             }
             break;
   }
   
    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);

    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
    if(addressBook->contactCount==0)
    {
        populateAddressBook(addressBook);
    }
}

void saveAndExit(AddressBook *addressBook) {
   saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program

}
#include <ctype.h>

static int attempts = 0;

int getvalidname(char *str)
{
    int i, count = 0;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(isdigit(str[i]))
        {
            printf("Name should not contain numbers\n");
            count++;
            break;
        }
    }

    if(count)
        return 1;
    else
    {
        for(i = 0; str[i] != '\0'; i++)
        {
            if(!((str[i] >= 'A' && str[i] <= 'Z') ||
                 (str[i] >= 'a' && str[i] <= 'z') ||
                 str[i] == ' '))
            {
                printf("Name should contain only alphabets\n");
                count++;
                break;
            }
        }

        if(count)
            return 1;
        else
        {
            if(strlen(str) < 3)
            {
                printf("Name should contain minimum 3 characters\n");
                count++;
            }

            if(count)
                return 1;
            else
                return 0;
        }
    }
}
int getname(AddressBook *addressBook)
{
    char str[50];

    printf("Enter the name : ");
    scanf(" %[^\n]", str);

    if(getvalidname(str))
    {
        attempts++;

        if(attempts >= 3)
        {
            printf("Maximum attempts reached\n");
            attempts = 0;
            return 0;
        }

        printf("Invalid name\n");
        return getname(addressBook);
    }
    else
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name, str);
        attempts = 0;
        return 1;
    }
}
static int attemptsp = 0;

int getvalidphone(char *str, AddressBook *addressBook)
{
    int i, count = 0;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(!isdigit(str[i]))
        {
            printf("Phone number should contain only digits\n");
            count++;
            break;
        }
    }

    if(count)
        return 1;
    else
    {
        if(strlen(str) != 10)
        {
            printf("Phone number should contain 10 digits\n");
            count++;
        }

        if(count)
            return 1;
        else
        {
            if(str[0] < '6' || str[0] > '9')
            {
                printf("Phone number should start with 6-9\n");
                count++;
            }

            if(count)
                return 1;
            else
            {
                for(i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(str, addressBook->contacts[i].phone) == 0)
                    {
                        printf("Phone number already exists\n");
                        count++;
                        break;
                    }
                }

                if(count)
                    return 1;
                else
                    return 0;
            }
        }
    }
}
int getphone(AddressBook *addressBook)
{
    char str[20];

    printf("Enter the phone number : ");
    scanf("%s", str);

    if(getvalidphone(str, addressBook))
    {
        attemptsp++;

        if(attemptsp >= 3)
        {
            printf("Maximum attempts reached\n");
            attemptsp = 0;
            return 0;
        }

        printf("Invalid phone number\n");
        return getphone(addressBook);
    }
    else
    {
        strcpy(addressBook->contacts[addressBook->contactCount].phone, str);
        attemptsp = 0;
        return 1;
    }
}
static int attemptse = 0;

int getvalidemail(char *str, AddressBook *addressBook)
{
    int i, count = 0;
    int at = 0, dot = 0;

    for(i = 0; str[i] != '\0'; i++)
    {
        if(!(isalnum(str[i]) || str[i] == '@' || str[i] == '.'))
        {
            printf("Invalid character in email\n");
            count++;
            break;
        }

        if(str[i] == '@')
            at++;

        if(str[i] == '.')
            dot++;
    }

    if(count)
        return 1;
    else
    {
        if(at != 1)
        {
            printf("Email should contain one @\n");
            count++;
        }

        if(count)
            return 1;
        else
        {
            if(dot < 1)
            {
                printf("Email should contain '.'\n");
                count++;
            }

            if(count)
                return 1;
            else
            {
                char *ptr = strchr(str, '@');

               if(ptr == NULL || strchr(ptr, '.') == NULL)
{
    printf("'.' should be after '@'\n");
    count++;
}

if(count)
    return 1;
else
{
    /* Check for consecutive dots */
    for(i = 0; str[i + 1] != '\0'; i++)
    {
        if(str[i] == '.' && str[i + 1] == '.')
        {
            printf("Email should not contain consecutive dots\n");
            count++;
            break;
        }
    }

    if(count)
        return 1;
    else
    {
        char *dot = strrchr(str, '.');   // Find the last '.'

if (dot == NULL || strlen(dot + 1) < 2)
{
    printf("Extension should contain at least 2 characters.\n");
    count++;
}

        if(count)
            return 1;
        else
        {
            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(str, addressBook->contacts[i].email) == 0)
                {
                    printf("Email already exists\n");
                    count++;
                    break;
                }
            }

            if(count)
                return 1;
            else
                return 0;
        }
    }
}

                   
                }
            }
        }
    }

int getemail(AddressBook *addressBook)
{
    char str[50];

    printf("Enter the email : ");
    scanf("%s", str);

    if(getvalidemail(str, addressBook))
    {
        attemptse++;

        if(attemptse >= 3)
        {
            printf("Maximum attempts reached\n");
            attemptse = 0;
            return 0;
        }

        printf("Invalid email\n");
        return getemail(addressBook);
    }
    else
    {
        strcpy(addressBook->contacts[addressBook->contactCount].email, str);
        addressBook->contactCount++;
        attemptse = 0;
        return 1;
    }
}


int validateEmail(char email[])
{
    int atCount = 0, atPos = -1, dotPos = -1;

    if(email[0] >= '0' && email[0] <= '9')
    {
        printf("Email should not start with a number\n");
        return 0;
    }

    for(int i = 0; email[i] != '\0'; i++)
    {
        char ch = email[i];

        if(ch == '@')
        {
            atCount++;
            atPos = i;
        }

        if(ch >= 'A' && ch <= 'Z')
        {
            printf("Email should not contain uppercase letters\n");
            return 0;
        }

        if(!((ch >= 'a' && ch <= 'z') ||
             (ch >= '0' && ch <= '9') ||
             ch == '@' || ch == '.'))
        {
            printf("Invalid symbol '%c'\n", ch);
            return 0;
        }
    }

    if(atCount == 0)
    {
        printf("Missing '@'\n");
        return 0;
    }

    if(atCount > 1)
    {
        printf("Multiple '@' symbols are not allowed\n");
        return 0;
    }

    for(int i = 0; i < atPos; i++)
    {
        if(email[i] == '.')
        {
            printf("'.' should come after '@'\n");
            return 0;
        }
    }

    for(int i = atPos + 1; email[i] != '\0'; i++)
    {
        if(email[i] == '.')
        {
            dotPos = i;
            break;
        }
    }

    if(dotPos == -1)
    {
        printf("Missing '.' after '@'\n");
        return 0;
    }

    if(dotPos == atPos + 1)
    {
        printf("Domain name missing\n");
        return 0;
    }

   for(int i = dotPos + 1; email[i] != '\0'; i++)
{
    if(!(email[i] >= 'a' && email[i] <= 'z'))
    {
        printf("Invalid extension\n");
        return 0;
    }
}

    if(strlen(email + dotPos + 1) <= 2)
    {
        printf("Extension should contain more than 2 characters\n");
        return 0;
    }

    for(int i = dotPos + 1; email[i] != '\0'; i++)
    {
        if(!((email[i] >= 'a' && email[i] <= 'z') ||
             (email[i] >= '0' && email[i] <= '9')))
        {
            printf("Invalid extension\n");
            return 0;
        }
    }

    return 1;
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
    Contact newcontact;
    int attempts=0;
    printf("Only 3 attempts are allowed to enter a valid name\n");
    while(attempts<3)
    {
       
        printf("Enter Name :");
        scanf(" %[^\n]",newcontact.name);
        if(strlen(newcontact.name)<4)
        {
            printf("Name should have more than 4 character");
            attempts++;
            continue;
        }
       
        if(newcontact.name[0]>='0' && newcontact.name[0]<='9')
        {
            printf("Name should not start with a number\n");
            attempts++;
            continue;

        }
        else
        {
            printf("Your name is valid\n");
            break;
        }
        
    }
    if(attempts==3)
    {
        printf("Maximum attempts reached.\n");
        return;
    }
    printf("Only 3 attempts are allowed to enter a valid Phone no\n");
    while(attempts<3)
    {
        int duplicate=0;
        printf("Enter Phone no :");
        scanf("%s",newcontact.phone);
        if(strlen(newcontact.phone)!=10 || newcontact.phone[0]<'6' || newcontact.phone[0]>'9' || strspn(newcontact.phone, "0123456789")!=10)
        {
            printf("Invalid phone number. Please enter a valid 10-digit number starting with 6-9.\n");
            attempts++;
            continue;
        }
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone, newcontact.phone)==0)
            {
                duplicate=1;
                break;
            }
        }
        if(duplicate)
        {
            printf("Phone number is already existing, please enter a new number\n");
            attempts++;
            continue;
        }
       
            printf("Your number is valid\n");
            break;
        }
       
        if(attempts==3)
        {
            printf("Maximum attempts reached.\n");
            return;
        }
       
    

printf("Only 3 attempts are allowed to enter a valid Email\n");



while(attempts < 3)
{
    printf("Enter Email : ");
    scanf("%s", newcontact.email);

    /* Validate email format */
    if(!validateEmail(newcontact.email))
    {
        attempts++;
        continue;
    }

    /* Duplicate email check */
    int duplicate = 0;

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].email, newcontact.email) == 0)
        {
            duplicate = 1;
            break;
        }
    }

    if(duplicate)
    {
        printf("Email already exists.\n");
        attempts++;
        continue;
    }

    printf("Your email is valid.\n");
    break;
}

if(attempts == 3)
{
    printf("Maximum attempts reached.\n");
    return;
}


addressBook->contacts[addressBook->contactCount++] = newcontact;
printf("\nContact created successfully.\n");
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    Contact search;
    int choice,found,attempts;
    while(1)
    {
        printf("Search by :\n1. Name\n2. Phone\n3. Email\n4. Exit\n");
        printf("Enter Your choice :");
        scanf("%d",&choice);
        if(choice==4)
        {
            printf("Invalid choice\n");
            break;
        }
        switch(choice)
        {
            case 1 :
            attempts=0;
            printf("Only 3 attempts are allowed to enter a valid name\n");
            while(attempts<3)
            {
                found=0;
                printf("Enter the name :");
                scanf(" %[^\n]",search.name);
                if(strlen(search.name)<4)
        {
            printf("Name should have more than 4 character");
            attempts++;
            continue;
        }
                if(search.name[0]>='0' && search.name[0]<='9')
                {
                    printf("Name should not start with digit\n");
                    attempts++;
                    continue;
                }
                for(int i=0;search.name[i]!='\0';i++)
                {
                    if(!((search.name[i]>='A' && search.name[i]<='Z') || (search.name[i]>='a' && search.name[i]<='z') || search.name[i]==' '))
                    {
                        printf("Invalid name only alphabets are allowed\n");
                        attempts++;
                        found=-1;
                        break;
                    }
                }
                if(found==-1)
                continue;
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].name,search.name)==0)
                    {
                        printf("Contact found :\nName : %s\nPhone : %s\nEmail : %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        found=1;
                        break;
                    }
                }
                if(found)
                {
                    break;
                }
                printf("Contact not found\n");
                attempts++;
                continue;
            

            }
            break;
            case 2 :
            attempts=0;
            printf("Only 3 attempts are allowed\n");
            while(attempts<3)
            {
                found=0;
                printf("Enter the phone number :");
                scanf("%s",search.phone);
                if(strlen(search.phone)!=10 || search.phone[0]<'6' || search.phone[0]>'9' || strspn(search.phone, "0123456789")!=10)
                {
                    printf("Invalid phone number.Please enter a valid 10 digit number starting with 6-9\n");
                    attempts++;
                    continue;
                }
                for(int i=0;i<addressBook->contactCount;i++)
                {
                    if(strcmp(addressBook->contacts[i].phone,search.phone)==0)
                    {
                        printf("Contact found :\nName : %s\nPhone : %s\nEmail :%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                        found=1;
                        break;
                    }
                }if(found)
                {
                break;
                }
                printf("Contact not found\n");
                attempts++;
                continue;
            }
            break;
           case 3:
    attempts = 0;

    while (attempts < 3)
    {
        found = 0;

        printf("Enter the email : ");
        scanf("%s", search.email);

        if (!validateEmail(search.email))
        {
            attempts++;
            continue;
        }

        /* Search the contact */
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, search.email) == 0)
            {
                printf("Contact found:\n");
                printf("Name  : %s\n", addressBook->contacts[i].name);
                printf("Phone : %s\n", addressBook->contacts[i].phone);
                printf("Email : %s\n", addressBook->contacts[i].email);

                found = 1;
                break;
            }
        }

        if (found)
            break;

        printf("Contact not found.\n");
        attempts++;
    }

    break;          
        }
    }
    
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    if(addressBook->contactCount ==0)
    {
        printf("No contacts available to edit.\n");
        return;
    }
    listContacts(addressBook, 1);
    int serial;
    printf("Enter the index number to edit.\n");
    scanf("%d",&serial);
    if(serial<1 || serial>addressBook->contactCount)
    {
        printf("Invalid index number.\n");
        return;
    }
    int index=serial-1;
    int choice;
    while(1)
    {
        printf("Select the field to edit:\n1.Name\n2.phone\n3.Email\n4.Exit\n");
        printf("Enter your choice:");
        scanf("%d",&choice);
        if(choice==4)
        {
            break;
        }
        int attempts=0;
        switch(choice)
        {
            case 1 :
            char newname[50];
            printf("Only 3 attempts are allowed\n");
            while(attempts<3)
            {
                printf("Enter the new name :");
                scanf(" %[^\n]",newname);
                if(strlen(newname)<4)
        {
            printf("Name should have more than 4 character");
            attempts++;
            continue;
        }
                if(newname[0]>='0' && newname[0]<='9')
                {
                    printf("Name should not start with digit\n");
                    attempts++;
                    continue;
                }
                strcpy(addressBook->contacts[index].name,newname);
                printf("Name updated successfully\n");
                break;
            }
            if(attempts==3)
            {
                printf("Maximum attempts reached.\n");
                
            }
            break;
          

        
        case 2 :
        char newphone[15];
        printf("Only 3 attempts are allowed\n");
        while(attempts<3)
        {
            int duplicate=0;
            printf("Enter the new phone no\n");
            scanf("%s",newphone);
            if(strlen(newphone)!=10 || newphone[0]<'6' || newphone[0]>'9' || strspn(newphone, "0123456789")!=10)
            {
                printf("Invalid phone no. please enter a valid 10 digit number starting with 6-9\n");
                attempts++;
                continue;
            }
            for(int i=0;i<addressBook->contactCount;i++)
            {
                if(i!=index && strcmp(addressBook->contacts[i].phone,newphone)==0)
                {
                    duplicate=1;
                    break;
                }
            }
                if(duplicate)
                {
                    printf("phone number already exsists.please enter a new number\n");
                    attempts++;
                    continue;
                }
                strcpy(addressBook->contacts[index].phone,newphone);
                printf("Phone number updated successfully\n");
                break;
            }
            if(attempts==3)
            {
                printf("Maximum attempts reached.\n");
            }
            break;
           case 3:
{
    char newemail[50];
    attempts = 0;

    printf("Only 3 attempts are allowed\n");

    while (attempts < 3)
    {
        printf("Enter the new email : ");
        scanf("%s", newemail);

        /* Validate email format */
        if (!validateEmail(newemail))
        {
            attempts++;
            continue;
        }

        /* Duplicate email check */
        int duplicate = 0;

        for (int i = 0; i < addressBook->contactCount; i++)
        {
            if (i != index &&
                strcmp(addressBook->contacts[i].email, newemail) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            printf("Email already exists. Please enter a new email.\n");
            attempts++;
            continue;
        }

        strcpy(addressBook->contacts[index].email, newemail);
        printf("Email updated successfully.\n");
        break;
    }

    if (attempts == 3)
    {
        printf("Maximum attempts reached.\n");
    }

    break;
}
        
}   
    
}
}
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    if(addressBook->contactCount==0)
    {
        printf("No contact available to delete.\n");
        return;
    }

    int choice;
    printf("Delete by :\n1. Name (from list)\n2. Phone\n3. Email\n");
    printf("Enter your choice :");
    scanf("%d",&choice);

    int index=-1;

    if(choice==1)
    {
        listContacts(addressBook, 1);
        int serial;
        printf("Enter the index number to delete :");
        scanf("%d",&serial);
        if(serial<1 || serial>addressBook->contactCount)
        {
            printf("Invalid index Number\n");
            return;
        }
        index=serial-1;
    }
    else if(choice==2)
    {
        char phone[15];
        printf("Enter the phone number :");
        scanf("%s",phone);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].phone,phone)==0)
            {
                index=i;
                break;
            }
        }
        if(index==-1)
        {
            printf("Contact not found\n");
            return;
        }
    }
    else if(choice==3)
    {
        char email[50];
        printf("Enter the email :");
        scanf("%s",email);
        for(int i=0;i<addressBook->contactCount;i++)
        {
            if(strcmp(addressBook->contacts[i].email,email)==0)
            {
                index=i;
                break;
            }
        }
        if(index==-1)
        {
            printf("Contact not found\n");
            return;
        }
    }
    else
    {
        printf("Invalid choice\n");
        return;
    }

    printf("Are you sure you want to delete the contact %s? (y/n):",addressBook->contacts[index].name);
    char confirm;
    scanf(" %c",&confirm);
    if(confirm !='y' && confirm != 'Y')
    {
        printf("Delete cancelled\n");
        return;
    }
    for(int i=index;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];
    }

    addressBook->contactCount--; 
    printf("Contact deleted successfully.\n");

}