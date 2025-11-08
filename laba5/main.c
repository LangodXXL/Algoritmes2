#include "header.h"

int main() {
    char input_filename[256];
    char output_filename[256];

    printf("Enter input filename: ");
    if (scanf("%255s", input_filename) != 1) {
        printf("Error reading input filename\n");
        return 1;
    }

    printf("Enter output filename: ");
    if (scanf("%255s", output_filename) != 1) {
        printf("Error reading output filename\n");
        return 1;
    }

    process_file(input_filename, output_filename);
    return 0;
}