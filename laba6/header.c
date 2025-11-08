#include "header.h"

Student* read_students_from_file(const char *filename, int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file %s\n", filename);
        return NULL;
    }

    *count = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        (*count)++;
    }
    rewind(file);

    Student *students = malloc(*count * sizeof(Student));
    if (!students) {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < *count; i++) {
        if (fgets(buffer, sizeof(buffer), file)) {
            students[i].grades = malloc(EXAMS_COUNT * sizeof(unsigned char));
            if (!students[i].grades) {
                for (int j = 0; j < i; j++) {
                    free(students[j].grades);
                }
                free(students);
                fclose(file);
                return NULL;
            }

            int result = sscanf(buffer, "%u %s %s %s %hhu %hhu %hhu %hhu %hhu",
                   &students[i].id,
                   students[i].first_name,
                   students[i].last_name,
                   students[i].group,
                   &students[i].grades[0],
                   &students[i].grades[1],
                   &students[i].grades[2],
                   &students[i].grades[3],
                   &students[i].grades[4]);
            if (result != 9) {
                printf("Incorrect data student\n");
                 for (int j = 0; j <= i; j++) {
                    free(students[j].grades); 
                    }
                free(students);
                fclose(file);
                return NULL;
            }
        }
    }
    

    fclose(file);
    return students;
}

void free_students(Student *students, int count) {
    for (int i = 0; i < count; i++) {
        free(students[i].grades);
    }
    free(students);
}

void find_by_id(Student *students, int count, unsigned int id, Student **result, int *result_count) {
    *result_count = 0;
    *result = malloc(count * sizeof(Student));
    
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            (*result)[*result_count] = students[i];
            (*result_count)++;
        }
    }
}

void find_by_last_name(Student *students, int count, const char *last_name, Student **result, int *result_count) {
    *result_count = 0;
    *result = malloc(count * sizeof(Student));
    
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].last_name, last_name) == 0) {
            (*result)[*result_count] = students[i];
            (*result_count)++;
        }
    }
}

void find_by_first_name(Student *students, int count, const char *first_name, Student **result, int *result_count) {
    *result_count = 0;
    *result = malloc(count * sizeof(Student));
    
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].first_name, first_name) == 0) {
            (*result)[*result_count] = students[i];
            (*result_count)++;
        }
    }
}

void find_by_group(Student *students, int count, const char *group, Student **result, int *result_count) {
    *result_count = 0;
    *result = malloc(count * sizeof(Student));
    
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].group, group) == 0) {
            (*result)[*result_count] = students[i];
            (*result_count)++;
        }
    }
}

int compare_by_id(const void *a, const void *b) {
    const Student *studentA = (const Student*)a;
    const Student *studentB = (const Student*)b;
    return studentA->id - studentB->id;
}

int compare_by_last_name(const void *a, const void *b) {
    const Student *studentA = (const Student*)a;
    const Student *studentB = (const Student*)b;
    return strcmp(studentA->last_name, studentB->last_name);
}

int compare_by_first_name(const void *a, const void *b) {
    const Student *studentA = (const Student*)a;
    const Student *studentB = (const Student*)b;
    return strcmp(studentA->first_name, studentB->first_name);
}

int compare_by_group(const void *a, const void *b) {
    const Student *studentA = (const Student*)a;
    const Student *studentB = (const Student*)b;
    return strcmp(studentA->group, studentB->group);
}

float calculate_average_grade(const Student *student) {
    float sum = 0;
    for (int i = 0; i < EXAMS_COUNT; i++) {
        sum += student->grades[i];
    }
    return sum / EXAMS_COUNT;
}

float calculate_overall_average(Student *students, int count) {
    float total_sum = 0;
    for (int i = 0; i < count; i++) {
        total_sum += calculate_average_grade(&students[i]);
    }
    return total_sum / count;
}

void print_student(const Student *student) {
    printf("ID: %u, Name: %s %s, Group: %s, Grades: ",
           student->id, student->first_name, student->last_name, student->group);
    for (int i = 0; i < EXAMS_COUNT; i++) {
        printf("%u ", student->grades[i]);
    }
    printf(", Average: %.2f\n", calculate_average_grade(student));
}

void print_students(Student *students, int count) {
    for (int i = 0; i < count; i++) {
        print_student(&students[i]);
    }
}

void save_student_by_id_to_trace(Student *students, int count, unsigned int id, const char *trace_file) {
    FILE *file = fopen(trace_file, "a");
    if (!file) {
        printf("Error: Cannot open trace file %s\n", trace_file);
        return;
    }

    Student *result;
    int result_count;
    find_by_id(students, count, id, &result, &result_count);

    if (result_count > 0) {
        fprintf(file, "Student by ID %u\n", id);
        for (int i = 0; i < result_count; i++) {
            fprintf(file, "Name: %s %s, Group: %s, Average: %.2f\n",
                    result[i].first_name, result[i].last_name,
                    result[i].group, calculate_average_grade(&result[i]));
        }
        fprintf(file, "\n");
    } else {
        fprintf(file, "Student with ID %u not found\n\n", id);
    }

    free(result);
    fclose(file);
}

void save_top_students_to_trace(Student *students, int count, const char *trace_file) {
    FILE *file = fopen(trace_file, "a");
    if (!file) {
        printf("Error: Cannot open trace file %s\n", trace_file);
        return;
    }

    float overall_avg = calculate_overall_average(students, count);
    
    fprintf(file, "Students with average (%.2f)\n", overall_avg);
    for (int i = 0; i < count; i++) {
        float avg = calculate_average_grade(&students[i]);
        if (avg > overall_avg) {
            fprintf(file, "%s %s (Average: %.2f)\n", 
                    students[i].last_name, students[i].first_name, avg);
        }
    }
    fprintf(file, "\n");

    fclose(file);
}

void interactive_menu(Student *students, int count, const char *trace_file) {
    int choice;
    
    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Search by ID\n");
        printf("2. Search by last name\n");
        printf("3. Search by first name\n");
        printf("4. Search by group\n");
        printf("5. Sort by ID\n");
        printf("6. Sort by last name\n");
        printf("7. Sort by first name\n");
        printf("8. Sort by group\n");
        printf("9. Save student by ID to trace file\n");
        printf("10. Save top students to trace file\n");
        printf("11. Display all students\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                unsigned int id;
                printf("Enter ID: ");
                scanf("%u", &id);
                Student *result;
                int result_count;
                find_by_id(students, count, id, &result, &result_count);
                if (result_count > 0) {
                    print_students(result, result_count);
                } else {
                    printf("No students found with ID %u\n", id);
                }
                free(result);
                break;
            }
            case 2: {
                char last_name[MAX_NAME_LENGTH];
                printf("Enter last name: ");
                scanf("%s", last_name);
                Student *result;
                int result_count;
                find_by_last_name(students, count, last_name, &result, &result_count);
                if (result_count > 0) {
                    print_students(result, result_count);
                } else {
                    printf("No students found with last name %s\n", last_name);
                }
                free(result);
                break;
            }
            case 3: {
                char first_name[MAX_NAME_LENGTH];
                printf("Enter first name: ");
                scanf("%s", first_name);
                Student *result;
                int result_count;
                find_by_first_name(students, count, first_name, &result, &result_count);
                if (result_count > 0) {
                    print_students(result, result_count);
                } else {
                    printf("No students found with first name %s\n", first_name);
                }
                free(result);
                break;
            }
            case 4: {
                char group[MAX_GROUP_LENGTH];
                printf("Enter group: ");
                scanf("%s", group);
                Student *result;
                int result_count;
                find_by_group(students, count, group, &result, &result_count);
                if (result_count > 0) {
                    print_students(result, result_count);
                } else {
                    printf("No students found in group %s\n", group);
                }
                free(result);
                break;
            }
            case 5: {
                qsort(students, count, sizeof(Student), compare_by_id);
                printf("Students sorted by ID:\n");
                print_students(students, count);
                break;
            }
            case 6: {
                qsort(students, count, sizeof(Student), compare_by_last_name);
                printf("Students sorted by last name:\n");
                print_students(students, count);
                break;
            }
            case 7: {
                qsort(students, count, sizeof(Student), compare_by_first_name);
                printf("Students sorted by first name:\n");
                print_students(students, count);
                break;
            }
            case 8: {
                qsort(students, count, sizeof(Student), compare_by_group);
                printf("Students sorted by group:\n");
                print_students(students, count);
                break;
            }
            case 9: {
                unsigned int id;
                printf("Enter ID to save to trace file: ");
                scanf("%u", &id);
                save_student_by_id_to_trace(students, count, id, trace_file);
                printf("Student data saved to trace file\n");
                break;
            }
            case 10: {
                save_top_students_to_trace(students, count, trace_file);
                printf("Top students data saved to trace file\n");
                break;
            }
            case 11: {
                printf("All students:\n");
                print_students(students, count);
                break;
            }
            case 0: {
                printf("Exiting...\n");
                return;
            }
            default: {
                printf("Invalid option. Please try again.\n");
                break;
            }
        }
    }
}