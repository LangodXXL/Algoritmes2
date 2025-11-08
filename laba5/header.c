#include "header.h"
#include <ctype.h>
#include <string.h>

void process_file(const char* input_filename, const char* output_filename) {
    FILE* input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        printf("Error opening file '%s'\n", input_filename);
        return;
    }
    
    FILE* output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        printf("Error opening file '%s'\n", output_filename);
        fclose(input_file);
        return;
    }
    
    char stBuffer[256];
    char buffer[TARGET_LENGTH];
    
    while (fgets(stBuffer, sizeof(stBuffer), input_file) != NULL) {
        if (strlen(stBuffer) == 0 || (strlen(stBuffer) == 1 && stBuffer[0] == '\n')) {
            continue;
        }
        int bufferIndex = 0;
        int cutPosition = 1;
        int prev = 0;
        while (stBuffer[cutPosition] != '\n' && bufferIndex < TARGET_LENGTH) {
            if (stBuffer[cutPosition] == stBuffer[prev] && stBuffer[prev] == ' ') {
                prev++;
                cutPosition++;
            } else {
                buffer[bufferIndex] = stBuffer[prev];
                bufferIndex++;
                cutPosition++;
                prev++;
            }
            if (bufferIndex == TARGET_LENGTH - 1) {
                if (buffer[bufferIndex] == ' ') {
                    fprintf(output_file, "%s\n", buffer);
                    bufferIndex = 0;
                } else {
                    while (stBuffer[cutPosition] != ' ') {
                    cutPosition--;
                    buffer[bufferIndex] = ' ';
                    bufferIndex--;
                    }
                    fprintf(output_file, "%s\n", buffer);
                    bufferIndex = 0;
                }
            }
        }

        // if (strlen(buffer) < 80) {
        //     fprintf(output_file, "%s\n", buffer);
        // } else {
        //     if (buffer[TARGET_LENGTH - 1] == ' ' || buffer[TARGET_LENGTH - 1] == '.') {
        //         fprintf(output_file, "%s\n", buffer);
        //     } else {
        //         while (stBuffer[cutPosition] != ' ') {
        //             cutPosition--;
        //             buffer[bufferIndex] = ' ';
        //             bufferIndex--;
        //         }
        //         fprintf(output_file, "%s\n", buffer);
        //     }
        // }
        
    
    fclose(input_file);
    fclose(output_file);
    printf("File processing completed successfully!\n");
    }
}