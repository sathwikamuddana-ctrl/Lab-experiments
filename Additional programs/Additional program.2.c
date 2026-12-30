
#include <stdio.h>
#include <stdlib.h>

struct student
{
    int rollno;
    char name[30];
    float marks;
};

int main()
{
    struct student s[100], temp;
    FILE *fp;
    int ch, n, i, r, found;

    while(1)
    {
        printf("\n\n--- STUDENT RECORD MANAGEMENT ---");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Update Student");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("\nEnter number of students: ");
                scanf("%d", &n);

                fp = fopen("student.dat", "ab");

                for(i = 0; i < n; i++)
                {
                    printf("\nEnter Roll Number: ");
                    scanf("%d", &s[i].rollno);

                    printf("Enter Name: ");
                    scanf("%29s", s[i].name);

                    printf("Enter Marks: ");
                    scanf("%f", &s[i].marks);

                    fwrite(&s[i], sizeof(s[i]), 1, fp);
                }

                fclose(fp);
                printf("\nRecords added successfully!");
                break;

            case 2:
                fp = fopen("student.dat", "rb");

                if(fp == NULL)
                {
                    printf("\nNo records found!");
                    break;
                }

                printf("\nRoll No\tName\tMarks\n");

                while(fread(&temp, sizeof(temp), 1, fp) == 1)
                {
                    printf("%d\t%s\t%.2f\n",
                           temp.rollno, temp.name, temp.marks);
                }

                fclose(fp);
                break;

            case 3:
                fp = fopen("student.dat", "rb");

                if(fp == NULL)
                {
                    printf("\nNo records found!");
                    break;
                }

                FILE *ft;
                ft = fopen("temp.dat", "wb");

                printf("\nEnter Roll Number to update: ");
                scanf("%d", &r);

                found = 0;

                while(fread(&temp, sizeof(temp), 1, fp) == 1)
                {
                    if(temp.rollno == r)
                    {
                        printf("Enter New Name: ");
                        scanf("%29s", temp.name);

                        printf("Enter New Marks: ");
                        scanf("%f", &temp.marks);

                        found = 1;
                    }

                    fwrite(&temp, sizeof(temp), 1, ft);
                }

                fclose(fp);
                fclose(ft);

                remove("student.dat");
                rename("temp.dat", "student.dat");

                if(found)
                    printf("\nRecord updated successfully!");
                else
                    printf("\nStudent not found!");

                break;

            case 4:
                exit(0);

            default:
                printf("\nInvalid Choice!");
        }
    }

    return 0;
}
