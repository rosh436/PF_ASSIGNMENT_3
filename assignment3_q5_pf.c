#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <error.h>

#define INITIAL_CAPACITY 4
#define MAX_INPUT 1024  // safe long-line buffer size
//why dynamic memoery is more efficient than fixed-size rows.
/*Using malloc and realloc means only the memory needed is used.
Each line uses strlen + 1 bytes ? no wasted memory from fixed-size rows (e.g., 1000 chars per line even if user typed 5 chars).
Pointer shifting (memmove) is fast because only pointer addresses move, not the full strings. 
realloc automatically expands or shrinks the buffer, avoiding manual copying and reducing fragmentation.*/

void handleAllocError() {
    fprintf(stderr, "ERROR: Memory allocation failed.\n");
    exit(1);
}

// Insert a line at a specific index
void insertLine(char ***lines, int *count, int *capacity, int index, const char *text) {
    if (index < 0 || index > *count) {
        printf("Invalid insertion index.\n");
        return;
    }

    // Grow array if needed
    if (*count == *capacity) {
        *capacity *= 2;
        char **temp = realloc(*lines, (*capacity) * sizeof(char*));
        if (!temp) handleAllocError();
        *lines = temp;
    }

    // Shift pointers to create space
    memmove(&((*lines)[index + 1]), &((*lines)[index]),
            (*count - index) * sizeof(char*));

    // Allocate exact memory for new line
    (*lines)[index] = malloc(strlen(text) + 1);
    if (!(*lines)[index]) handleAllocError();
    strcpy((*lines)[index], text);

    (*count)++;
}

void deleteLine(char ***lines, int *count, int index) {
    if (index < 0 || index >= *count) {
        printf("Invalid deletion index.\n");
        return;
    }

    free((*lines)[index]);  // free actual string

    // Shift remaining pointers downward
    memmove(&((*lines)[index]), &((*lines)[index + 1]),
            (*count - index - 1) * sizeof(char*));

    (*count)--;
}
void printAllLines(char **lines, int count) {
	int i;
    printf("\n--- TEXT BUFFER ---\n");
    for (i = 0; i < count; i++)
        printf("%d: %s\n", i, lines[i]);
}

// reduce extra allocated capacity
void shrinkToFit(char ***lines, int count) {
    char **temp = realloc(*lines, count * sizeof(char*));
    if (!temp && count > 0) handleAllocError();
    *lines = temp;
    printf("Capacity reduced to %d.\n", count);
}

// Save lines to a file
void saveToFile(char **lines, int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    int i;
    if (!fp) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (i = 0; i < count; i++)
        fprintf(fp, "%s\n", lines[i]);

    fclose(fp);
    printf("File saved.\n");
}
// Load lines from file (rebuild dynamic structure)

void loadFromFile(char ***lines, int *count, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    int i;
    if (!fp) {
        printf("File not found.\n");
        return;
    }

    for (i = 0; i < *count; i++) free((*lines)[i]);
    free(*lines);

    *capacity = INITIAL_CAPACITY;
    *count = 0;
    *lines = malloc((*capacity) * sizeof(char*));
    if (!*lines) handleAllocError();

    char buffer[MAX_INPUT];

    while (fgets(buffer, MAX_INPUT, fp)) {
        buffer[strcspn(buffer, "\n")] = 0; // remove newline
        insertLine(lines, count, capacity, *count, buffer);
    }

    fclose(fp);
    printf("File loaded.\n");
}

void freeAll(char ***lines, int *count) {
	int i;
    for (i = 0; i < *count; i++)
        free((*lines)[i]);

    free(*lines);
    *lines = NULL;
    *count = 0;
}

int main() {
    char **lines = malloc(INITIAL_CAPACITY * sizeof(char*));
    if (!lines) handleAllocError();

    int count = 0;
    int capacity = INITIAL_CAPACITY;

    int choice;
    char buffer[MAX_INPUT];
    int index;

    while (1) {
        printf("\n--- TEXT EDITOR MENU ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Print Lines\n");
        printf("4. Shrink to Fit\n");
        printf("5. Save to File\n");
        printf("6. Load from File\n");
        printf("7. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar(); // remove leftover newline

        switch (choice) {
            case 1:
                printf("Enter index: ");
                scanf("%d", &index);
                getchar();
                printf("Enter text: ");
                fgets(buffer, MAX_INPUT, stdin);
                buffer[strcspn(buffer, "\n")] = 0;
                insertLine(&lines, &count, &capacity, index, buffer);
                break;

            case 2:
                printf("Enter index: ");
                scanf("%d", &index);
                getchar();
                deleteLine(&lines, &count, index);
                break;

            case 3:
                printAllLines(lines, count);
                break;

            case 4:
                shrinkToFit(&lines, count);
                break;

            case 5:
                saveToFile(lines, count, "output.txt");
                break;

            case 6:
                loadFromFile(&lines, &count, &capacity, "output.txt");
                break;

            case 7:
                freeAll(&lines, &count);
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

