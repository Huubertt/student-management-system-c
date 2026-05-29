#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

int validate_student_data(int age, float average)
{
    if (age <= 0 || age > 120)
    {
        printf("Invalid student age.\n");
        return 0;
    }
    else if (average <= 0.0f || average > 5.0f)
    {
        printf("Invalid student average.\n");
        return 0;
    }

    return 1;
}

void show_menu(void)
{
    printf("\n==== STUDENT MANAGEMENT SYSTEM ====\n");
    printf("1. Add student\n");
    printf("2. Print students\n");
    printf("3. Search student\n");
    printf("4. Edit student\n");
    printf("5. Remove student\n");
    printf("6. Find best student\n");
    printf("7. Save students to file\n");
    printf("8. Load students from file\n");
    printf("9. Sort students by average\n");
    printf("10. Show statistics\n");
    printf("11. Clear all students\n");
    printf("0. Exit\n");
    printf("Choose option: ");
}

Student *create_student(void)
{
    Student *student = malloc(sizeof(Student));
    if (student == NULL)
    {
        printf("Failed to create a student.\n");
        return NULL;
    }

    char name[100];
    printf("Enter name: ");
    if (scanf("%99s", name) != 1)
    {
        printf("Invalid student name.\n");
        free(student);
        return NULL;
    }
    student->name = malloc(strlen(name) + 1);
    if (student->name == NULL)
    {
        printf("Failed to create a student.\n");
        free(student);
        return NULL;
    }
    strcpy(student->name, name);

    printf("Enter age: ");
    if (scanf("%d", &student->age) != 1)
    {
        printf("Invalid student age.\n");
        free(student->name);
        free(student);
        return NULL;
    }

    printf("Enter average: ");
    if (scanf("%f", &student->average) != 1)
    {
        printf("Invalid student average.\n");
        free(student->name);
        free(student);
        return NULL;
    }

    int validation_result = validate_student_data(student->age, student->average);
    if (validation_result == 0)
    {
        free(student->name);
        free(student);
        return NULL;
    }

    student->next = NULL;
    return student;
}

void add_student_end(Student **head, Student *new_student)
{
    if (*head == NULL)
    {
        *head = new_student;
    }
    else
    {
        Student *current = *head;

        while (current->next != NULL)
        {
            current = current->next;
        }

        current->next = new_student;
    }
}

void print_single_student(Student *student)
{
    if (student == NULL)
    {
        printf("Student is NULL.\n");
        return;
    }

    printf("Name: %s | Age: %d | Average: %.2f\n",
        student->name,
        student->age,
        student->average);
}

void print_students(Student *head)
{
    if (head == NULL)
    {
        printf("\nStudent list is empty.\n");
        return;
    }

    Student *current = head;
    int index = 1;

    printf("\n===== STUDENT LIST =====\n");

    while (current != NULL)
    {
        printf("%d. ", index);
        print_single_student(current);

        current = current->next;
        index++;
    }
}

void free_students(Student *head)
{
    Student *current = head;

    while (current != NULL)
    {
        Student *next = current->next;
        free(current->name);
        free(current);
        current = next;
    }
}

Student *find_student_by_name(Student *head, const char *name)
{
    Student *current = head;

    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0)
        {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

int edit_student(Student *head, const char *name)
{
    Student *current = head;

    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0)
        {
            int new_age;
            float new_average;

            printf("Enter new age: ");
            if (scanf("%d", &new_age) != 1)
            {
                printf("Invalid student age.\n");
                return 0;
            }

            printf("Enter new average: ");
            if (scanf("%f", &new_average) != 1)
            {
                printf("Invalid student average.\n");
                return 0;
            }

            int validation_result = validate_student_data(new_age, new_average);
            if (validation_result == 0)
            {
                return 0;
            }

            current->age = new_age;
            current->average = new_average;

            return 1;
        }

        current = current->next;
    }

    return 0;
}

int remove_student(Student **head, const char *name)
{
    Student *current = *head;
    Student *prev = NULL;

    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0)
        {
            if (prev == NULL)
            {
                *head = current->next;
            }
            else
            {
                prev->next = current->next;
            }

            free(current->name);
            free(current);

            return 1;
        }

        prev = current;
        current = current->next;
    }

    return 0;
}

Student *find_best_student(Student *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    Student *current = head;
    Student *best = head;

    while (current != NULL)
    {
        if (current->average > best->average)
        {
            best = current;
        }

        current = current->next;
    }

    return best;
}

int save_students_to_file(Student *head, const char *filename)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("File could not be opened.\n");
        return 0;
    }

    Student *current = head;

    while (current != NULL)
    {
        fprintf(file, "%s %d %.2f\n",
            current->name,
            current->age,
            current->average);

        current = current->next;
    }

    fclose(file);
    return 1;
}

Student *create_student_from_data(const char *name, int age, float average)
{
    int validation_result = validate_student_data(age, average);
    if (validation_result == 0)
    {
        return NULL;
    }

    Student *student = malloc(sizeof(Student));

    if (student == NULL)
    {
        printf("Failed to create a student.\n");
        return NULL;
    }

    student->name = malloc(strlen(name) + 1);

    if (student->name == NULL)
    {
        printf("Failed to create a student.\n");
        free(student);
        return NULL;
    }

    strcpy(student->name, name);
    student->age = age;
    student->average = average;
    student->next = NULL;

    return student;
}

Student *load_students_from_file(const char *filename)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("File could not be opened.\n");
        return NULL;
    }

    Student *head = NULL;

    char name[100];
    int age;
    float average;

    while (fscanf(file, "%99s %d %f", name, &age, &average) == 3)
    {
        Student *new_student = create_student_from_data(name, age, average);

        if (new_student == NULL)
        {
            printf("Failed to create a student.\n");
            fclose(file);
            free_students(head);
            return NULL;
        }

        add_student_end(&head, new_student);
    }

    fclose(file);
    return head;
}

int sort_students_by_average(Student *head)
{
    if (head == NULL || head->next == NULL)
    {
        return 0;
    }

    Student *current = head;

    while (current != NULL)
    {
        Student *other = current->next;

        while (other != NULL)
        {
            if (other->average > current->average)
            {
                char *temp_name;
                int temp_age;
                float temp_average;

                temp_name = current->name;
                temp_age = current->age;
                temp_average = current->average;

                current->name = other->name;
                current->age = other->age;
                current->average = other->average;

                other->name = temp_name;
                other->age = temp_age;
                other->average = temp_average;
            }

            other = other->next;
        }

        current = current->next;
    }

    return 1;
}

int count_students(Student *head)
{
    Student *current = head;
    int count = 0;

    while (current != NULL)
    {
        count++;
        current = current->next;
    }

    return count;
}

float calculate_group_average(Student *head)
{
    if (head == NULL)
    {
        return 0.0f;
    }

    Student *current = head;
    float sum = 0;
    int count = 0;

    while (current != NULL)
    {
        sum += current->average;
        count++;
        current = current->next;
    }

    return sum / count;
}

void clear_students(Student **head)
{
    if (head == NULL)
    {
        return;
    }

    free_students(*head);
    *head = NULL;
}