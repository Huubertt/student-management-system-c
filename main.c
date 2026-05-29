#include <stdio.h>
#include "student.h"

int main(void)
{
    Student *head = NULL;
    int choice;

    do
    {
        show_menu();
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid choice.\n");
            free_students(head);
            return 1;
        }

        switch (choice)
        {
        case 1:
            {
                Student *new_student = create_student();
                if (new_student == NULL)
                {
                    printf("Failed to create a student.\n");
                    free_students(head);
                    return 1;
                }
                add_student_end(&head, new_student);
                printf("Student added successfully.\n");
                break;
            }
        case 2:
            {
                print_students(head);
                break;
            }
        case 3:
            {
                char name[100];

                printf("Enter student name to search: ");
                if (scanf("%99s", name) != 1)
                {
                    printf("Invalid student name.\n");
                    free_students(head);
                    return 1;
                }

                Student *found = find_student_by_name(head, name);

                if (found == NULL)
                {
                    printf("Student not found.\n");
                }
                else
                {
                    printf("\nStudent found:\n");
                    print_single_student(found);
                }

                break;
            }
        case 4:
            {
                char name[100];

                printf("Enter student name to edit: ");
                if (scanf("%99s", name) != 1)
                {
                    printf("Invalid student name.\n");
                    free_students(head);
                    return 1;
                }

                int edit_result = edit_student(head, name);

                if (edit_result == 0)
                {
                    printf("Student not found or invalid data.\n");
                }
                else
                {
                    printf("Student updated successfully.\n");
                }

                break;
            }
        case 5:
            {
                char name[100];

                printf("Enter student name to remove: ");
                if (scanf("%99s", name) != 1)
                {
                    printf("Invalid student name.\n");
                    free_students(head);
                    return 1;
                }

                int remove_result = remove_student(&head, name);

                if (remove_result == 0)
                {
                    printf("Student not found.\n");
                }
                else
                {
                    printf("Student removed successfully.\n");
                }

                break;
            }
        case 6:
            {
                Student *best = find_best_student(head);

                if (best == NULL)
                {
                    printf("Student list is empty.\n");
                }
                else
                {
                    printf("Best student:\n");
                    print_single_student(best);
                }

                break;
            }
        case 7:
            {
                int save_result = save_students_to_file(head, "students.txt");

                if (save_result == 0)
                {
                    printf("File save error.\n");
                }
                else
                {
                    printf("Students saved successfully.\n");
                }

                break;
            }
        case 8:
            {
                Student *loaded = load_students_from_file("students.txt");

                if (loaded == NULL)
                {
                    printf("File load error or file is empty.\n");
                }
                else
                {
                    free_students(head);
                    head = loaded;

                    printf("Students loaded successfully.\n");
                }

                break;
            }
        case 9:
            {
                int sort_result = sort_students_by_average(head);

                if (sort_result == 0)
                {
                    printf("Not enough students to sort.\n");
                }
                else
                {
                    printf("Student list sorted successfully.\n");
                }

                break;
            }
        case 10:
            {
                int count_result = count_students(head);

                if (count_result == 0)
                {
                    printf("Student list is empty.\n");
                }
                else
                {
                    float average_result = calculate_group_average(head);

                    printf("Number of students: %d\n", count_result);
                    printf("Group average: %.2f\n", average_result);
                }

                break;
            }
        case 11:
            {
                clear_students(&head);
                printf("Student list has been cleared.\n");
                break;
            }
        case 0:
            {
                printf("Exiting program...\n");
                break;
            }
        default:
            {
                printf("Invalid option.\n");
                break;
            }
        }
    } while (choice != 0);

    free_students(head);
    return 0;
}