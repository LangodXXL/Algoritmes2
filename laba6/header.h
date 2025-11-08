#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_GROUP_LENGTH 20
#define EXAMS_COUNT 5

typedef struct {
    unsigned int id;
    char first_name[MAX_NAME_LENGTH];
    char last_name[MAX_NAME_LENGTH];
    char group[MAX_GROUP_LENGTH];
    unsigned char *grades; 
} Student;

Student* read_students_from_file(const char *filename, int *count);
void free_students(Student *students, int count);


void find_by_id(Student *students, int count, unsigned int id, Student **result, int *result_count);
void find_by_last_name(Student *students, int count, const char *last_name, Student **result, int *result_count);
void find_by_first_name(Student *students, int count, const char *first_name, Student **result, int *result_count);
void find_by_group(Student *students, int count, const char *group, Student **result, int *result_count);


int compare_by_id(const void *a, const void *b);
int compare_by_last_name(const void *a, const void *b);
int compare_by_first_name(const void *a, const void *b);
int compare_by_group(const void *a, const void *b);


float calculate_average_grade(const Student *student);
float calculate_overall_average(Student *students, int count);
void print_student(const Student *student);
void print_students(Student *students, int count);

void save_student_by_id_to_trace(Student *students, int count, unsigned int id, const char *trace_file);
void save_top_students_to_trace(Student *students, int count, const char *trace_file);


void interactive_menu(Student *students, int count, const char *trace_file);

#endif