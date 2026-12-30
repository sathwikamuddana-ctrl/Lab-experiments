
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact
{
    char name[50];
    char phone[15];
    char email[50];
};

int main()
{
    struct Contact *c;
    int n = 0, choice, i, pos;
    char search[50];

    c = (struct Contact *)malloc(sizeof(struct Contact));

    if(c == NULL)
    {
        printf("Memory allocation failed");
        return 1;
    }

    while(1)
    {
        printf("\n\n--- CONTACT BOOK ---");
        printf("\n1. Add Contact");
        printf("\n2. Search Contact");
        printf("\n3. Delete Contact");
        printf("\n4. Display Contacts");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                c = (struct Contact *)realloc(
                    c, (n + 1) * sizeof(struct Contact));

                if(c == NULL)
                {
                    printf("Memory allocation failed");
                    return 1;
                }

                printf("Enter Name: ");
                scanf(" %49[^\n]", c[n].name);

                printf("Enter Phone: ");
                scanf("%14s", c[n].phone);

                printf("Enter Email: ");
                scanf("%49s", c[n].email);

                n++;
                printf("Contact added successfully!");
                break;

            case 2:
                printf("Enter name to search: ");
                scanf(" %49[^\n]", search);

                pos = -1;

                for(i = 0; i < n; i++)
                {
                    if(strcmp(c[i].name, search) == 0)
                    {
                        pos = i;
                        break;
                    }
                }

                if(pos != -1)
                {
                    printf("\nName: %s", c[pos].name);
                    printf("\nPhone: %s", c[pos].phone);
                    printf("\nEmail: %s", c[pos].email);
                }
                else
                    printf("Contact not found!");

                break;

            case 3:
                printf("Enter name to delete: ");
                scanf(" %49[^\n]", search);

                pos = -1;

                for(i = 0; i < n; i++)
                {
                    if(strcmp(c[i].name, search) == 0)
                    {
                        pos = i;
                        break;
                    }
                }

                if(pos != -1)
                {
                    for(i = pos; i < n - 1; i++)
                    {
                        c[i] = c[i + 1];
                    }

                    n--;

                    if(n > 0)
                    {
                        struct Contact *temp = realloc(
                            c, n * sizeof(struct Contact));

                        if(temp != NULL)
                            c = temp;
                    }

                    printf("Contact deleted successfully!");
                }
                else
                    printf("Contact not found!");

                break;

            case 4:
                if(n == 0)
                    printf("No contacts available!");
                else
                {
                    for(i = 0; i < n; i++)
                    {
                        printf("\n\nContact %d", i + 1);
                        printf("\nName: %s", c[i].name);
                        printf("\nPhone: %s", c[i].phone);
                        printf("\nEmail: %s", c[i].email);
                    }
                }
                break;

            case 5:
                free(c);
                printf("Exiting Contact Book...");
                return 0;

            default:
                printf("Invalid choice!");
        }
    }
}
