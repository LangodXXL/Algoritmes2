#include "header.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <students_file> <trace_file>\n", argv[0]);
        printf("Example: %s students.txt trace.log\n", argv[0]);
        return 1;
    }

    const char *students_file = argv[1];
    const char *trace_file = argv[2];

    int student_count = 0;
    Student *students = read_students_from_file(students_file, &student_count);
    
    if (!students) {
        printf("Error reading students from file\n");
        return 1;
    }
    
    interactive_menu(students, student_count, trace_file);
    
    free_students(students, student_count);
    return 0;
}