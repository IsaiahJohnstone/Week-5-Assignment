#include <stdio.h>
#include <string.h>
#include "roster.h"

int main(void)
{
    Roster r = {0};
    int choice;

    char first[32];
    char last[32];
    int id;
    double gpa;

    while (1)
    {
        printf("\n= Student Roster System =\n");
        printf("1. Add student\n");
        printf("2. Remove student (by ID)\n");
        printf("3. Find student (by ID)\n");
        printf("4. Find student (by last name)\n");
        printf("5. Sort by name\n");
        printf("6. Sort by GPA\n");
        printf("7. Print roster\n");
        printf("8. Quit\n");
        printf("Enter choice (1-8): ");

        fscanf(stdin,"%d", &choice);

        if (choice == 8)
        {
            break;
        }

        switch (choice)
        {
            case 1:
            {
                printf("First name: ");
                fscanf(stdin,"%31s", first);

                printf("Last name: ");
                fscanf(stdin,"%31s", last);

                printf("Student ID: ");
                fscanf(stdin,"%d", &id);

                printf("GPA: ");
                fscanf(stdin,"%lf", &gpa);

                Student s = create_student(first, last, id, gpa);

                int result = roster_add(&r, s);

                if (result == 1)
                {
                    printf("Student added.\n");
                }
                else if (result == 0)
                {
                    printf("Roster Full, Student Not Added\n");
                }
                else if (result == -1)
                {
                    printf("ID Already Exists, Student Not Added\n");
                }

                break;
            }

            case 2:
            {
                printf("Enter student ID: ");
                fscanf(stdin,"%d", &id);

                int result = roster_remove(&r, id);

                if (result == 1)
                {
                    printf("Student removed.\n");
                }
                else
                {
                    printf("Student Not Found\n");
                }

                break;
            }

            case 3:
            {
                printf("Enter student ID: ");
                fscanf(stdin,"%d", &id);

                Student *s = roster_find_by_id(&r, id);

                if (s != NULL)
                {
                    print_student(s);
                }
                else
                {
                    printf("Student not found\n");
                }

                break;
            }

            case 4:
            {
                printf("Enter last name: ");
                fscanf(stdin,"%31s", last);

                Student *s = roster_find_by_name(&r, last);

                if (s != NULL)
                {
                    print_student(s);
                }
                else
                {
                    printf("Student not found\n");
                }

                break;
            }

            case 5:
                roster_sort_by_name(&r);
                printf("Roster sorted by name.\n");
                break;

            case 6:
                roster_sort_by_gpa(&r);
                printf("Roster sorted by GPA.\n");
                break;

            case 7:
                print_roster(&r);
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    printf("Goodbye\n");
    return 0;
}