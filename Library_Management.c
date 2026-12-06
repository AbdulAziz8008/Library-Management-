#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addBook();
void viewBooks();
void searchBook();
void issueBook();
void returnBook();

int main()
{
    int choice;

    while (1)
    {
        printf("\n===================================\n");
        printf("    Library Management System      \n");
        printf("===================================\n");
        printf("1. Add New Book\n");
        printf("2. View All Books\n");
        printf("3. Search a Book\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Exit\n");
        printf("===================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            addBook();
        }
        else if (choice == 2)
        {
            viewBooks();
        }
        else if (choice == 3)
        {
            searchBook();
        }
        else if (choice == 4)
        {
            issueBook();
        }
        else if (choice == 5)
        {
            returnBook();
        }
        else if (choice == 6)
        {
            printf("Exiting the system. Thank you!\n");
            break; 
        }
        else
        {
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}


void addBook()
{
    FILE *file = fopen("library.txt", "a");
    int id, quantity;
    char name[50]; 

    if (file == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Book ID: ");
    scanf("%d", &id);
    printf("Enter Book Name: ");
    scanf("%s", name);
    printf("Enter Book Quantity: ");
    scanf("%d", &quantity);

    
    fprintf(file, "%d %s %d\n", id, name, quantity);
    fclose(file);
    printf("\nBook added successfully!\n");
}

void viewBooks()
{
    FILE *file = fopen("library.txt", "r");
    int id, quantity;
    char name[50];

    if (file == NULL)
    {
        printf("\nNo books found! Please add some books first.\n");
        return;
    }

    printf("\n-------------------------------------------------\n");
    printf("ID\t\tName\t\t\tQuantity\n");
    printf("-------------------------------------------------\n");

    while (fscanf(file, "%d %s %d", &id, name, &quantity) != EOF)
    {
        printf("%d\t\t%-20s\t%d\n", id, name, quantity);
    }

    fclose(file);
    printf("-------------------------------------------------\n");
}

void searchBook()
{
    FILE *file = fopen("library.txt", "r");
    int searchId, id, quantity, found = 0;
    char name[50];

    if (file == NULL)
    {
        printf("\nNo books found in the library.\n");
        return;
    }

    printf("\nEnter Book ID to search: ");
    scanf("%d", &searchId);

    while (fscanf(file, "%d %s %d", &id, name, &quantity) != EOF)
    {
        if (id == searchId)
        {
            printf("\n--- Book Found! ---\n");
            printf("ID: %d\nName: %s\nQuantity: %d\n", id, name, quantity);
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nBook with ID %d not found!\n", searchId);
    }

    fclose(file);
}

void issueBook()
{
    FILE *file = fopen("library.txt", "r");
    FILE *temp = fopen("temp.txt", "w"); 
    int searchId, id, quantity, found = 0;
    char name[50];

    if (file == NULL)
    {
        printf("\nLibrary is empty!\n");
        return;
    }

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &searchId);

    while (fscanf(file, "%d %s %d", &id, name, &quantity) != EOF)
    {
        if (id == searchId)
        {
            found = 1;
            if (quantity > 0)
            {
                quantity--; 
                printf("\nBook '%s' issued successfully!\n", name);
            }
            else
            {
                printf("\nSorry, this book is out of stock.\n");
            }
        }
        fprintf(temp, "%d %s %d\n", id, name, quantity);
    }

    fclose(file);
    fclose(temp);

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found == 0)
    {
        printf("\nInvalid Book ID!\n");
    }
}

void returnBook()
{
    FILE *file = fopen("library.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    int searchId, id, quantity, found = 0;
    char name[50];

    if (file == NULL)
    {
        printf("\nLibrary is empty!\n");
        return;
    }

    printf("\nEnter Book ID to return: ");
    scanf("%d", &searchId);

    while (fscanf(file, "%d %s %d", &id, name, &quantity) != EOF)
    {
        if (id == searchId)
        {
            found = 1;
            quantity++; 
            printf("\nBook '%s' returned successfully!\n", name);
        }
        fprintf(temp, "%d %s %d\n", id, name, quantity);
    }

    fclose(file);
    fclose(temp);

    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found == 0)
    {
        printf("\nInvalid Book ID! This book does not belong to our library.\n");
    }
}
