#include "roster.h"
#include <string.h>
#include <stdio.h>





Student create_student(const char *first, const char *last,
                       int id, double gpa)
{
    Student s;

    strncpy(s.first_name, first, sizeof(s.first_name) - 1);
    s.first_name[sizeof(s.first_name) - 1] = '\0';

    strncpy(s.last_name, last, sizeof(s.last_name) - 1);
    s.last_name[sizeof(s.last_name) - 1] = '\0';

    s.student_id = id;
    s.gpa = gpa;

    if (gpa < 0.0 || gpa > 4.0)
    {
        s.standing = GRADE_INVALID;
    }
    else if (gpa >= 3.5)
    {
        s.standing = GRADE_A;
    }
    else if (gpa >= 3.0)
    {
        s.standing = GRADE_B;
    }
    else if (gpa >= 2.0)
    {
        s.standing = GRADE_C;
    }
    else if (gpa >= 1.0)
    {
        s.standing = GRADE_D;
    }
    else
    {
        s.standing = GRADE_F;
    }

    return s;
}

int roster_add(Roster *r, Student s)
{
    int i;

    
    if (r->count >= MAX_STUDENTS)
    {
        return 0;
    }

    
    for (i = 0; i < r->count; i++)
    {
        if (r->students[i].student_id == s.student_id)
        {
            return -1;
        }
    }

    
    r->students[r->count] = s;
    r->count++;

    return 1;
}

int roster_remove(Roster *r, int student_id)
{
    int i, j;

    
    for (i = 0; i < r->count; i++)
    {
        if (r->students[i].student_id == student_id)
        {
            
            for (j = i; j < r->count - 1; j++)
            {
                r->students[j] = r->students[j + 1];
            }

            r->count--;
            return 1;
        }
    }

    return 0;
}

Student *roster_find_by_id(Roster *r, int student_id)
{
    int i;

    for (i = 0; i < r->count; i++)
    {
        if (r->students[i].student_id == student_id)
        {
            return &r->students[i];
        }
    }

    return NULL;
}



Student *roster_find_by_name(Roster *r, const char *last_name)
{
    int i;

    for (i = 0; i < r->count; i++)
    {
        if (strcmp(r->students[i].last_name, last_name) == 0)
        {
            return &r->students[i];
        }
    }

    return NULL;
}

void roster_sort_by_name(Roster *r)
{
    int i, j;
    Student temp;

    for (i = 0; i < r->count - 1; i++)
    {
        for (j = 0; j < r->count - i - 1; j++)
        {
            int last_cmp = strcmp(r->students[j].last_name,
                                  r->students[j + 1].last_name);

            int first_cmp = strcmp(r->students[j].first_name,
                                   r->students[j + 1].first_name);

            if (last_cmp > 0 ||
                (last_cmp == 0 && first_cmp > 0))
            {
                temp = r->students[j];
                r->students[j] = r->students[j + 1];
                r->students[j + 1] = temp;
            }
        }
    }
}

void roster_sort_by_gpa(Roster *r)
{
    int i, j;
    Student temp;

    for (i = 0; i < r->count - 1; i++)
    {
        for (j = 0; j < r->count - i - 1; j++)
        {
            if (r->students[j].gpa < r->students[j + 1].gpa)
            {
                temp = r->students[j];
                r->students[j] = r->students[j + 1];
                r->students[j + 1] = temp;
            }
        }
    }
}

void print_student(const Student *s)
{
    if (s == NULL)
    {
        printf("No Student to Print\n");
        return;
    }

    printf("[%d] %-15s, %-15s GPA: %.2f  Standing: %s\n",
           s->student_id,
           s->last_name,
           s->first_name,
           s->gpa,
           grade_to_string(s->standing));
}

void print_roster(const Roster *r)
{
    int i;

    printf("╔══════════════════════════════════════════════════╗\n");
    printf("║  Student Roster (%d students)                     ║\n",
           r->count);
    printf("╠══════════════════════════════════════════════════╣\n");

    for (i = 0; i < r->count; i++)
    {
        print_student(&r->students[i]);
    }

    printf("╠══════════════════════════════════════════════════╣\n");
    printf("║  Class average GPA: %.2f                         ║\n",
           roster_average_gpa(r));
    printf("╚══════════════════════════════════════════════════╝\n");
}

const char *grade_to_string(Grade g)
{
    switch (g)
    {
        case GRADE_A:
            return "A";
        case GRADE_B:
            return "B";
        case GRADE_C:
            return "C";
        case GRADE_D:
            return "D";
        case GRADE_F:
            return "F";
        case GRADE_INCOMPLETE:
            return "Incomplete";
        default:
            return "Unknown";
    }
}

double roster_average_gpa(const Roster *r)
{
    int i;
    double sum = 0.0;

    if (r->count == 0)
    {
        return 0.0;
    }

    for (i = 0; i < r->count; i++)
    {
        sum += r->students[i].gpa;
    }

    return sum / r->count;
}