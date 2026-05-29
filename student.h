#ifndef SYSTEM_ZARZADZANIA_STUDENTAMI_STUDENT_H
#define SYSTEM_ZARZADZANIA_STUDENTAMI_STUDENT_H

typedef struct Student
{
    char *name;
    int age;
    float average;
    struct Student *next;
} Student;

int validate_student_data(int age, float average);
void show_menu(void);
Student *create_student(void);
void add_student_end(Student **head, Student *new_student);
void print_single_student(Student *student);
void print_students(Student *head);
void free_students(Student *head);
Student *find_student_by_name(Student *head, const char *name);
int edit_student(Student *head, const char *name);
int remove_student(Student **head, const char *name);
Student *find_best_student(Student *head);
int save_students_to_file(Student *head, const char *filename);
Student *create_student_from_data(const char *name, int age, float average);
Student *load_students_from_file(const char *filename);
int sort_students_by_average(Student *head);
int count_students(Student *head);
float calculate_group_average(Student *head);
void clear_students(Student **head);

#endif