#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* readLine() {
    char buffer[1000];
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';

    char *line = malloc(strlen(buffer) + 1);
    if(!line) return NULL;
    strcpy(line, buffer);
    return line;
}

void insertLine(char ***lines, int *count, int *capacity, int index, char *text) {
    if(*count == *capacity) {
        *capacity *= 2;
        *lines = realloc(*lines, (*capacity) * sizeof(char*));
        if(!(*lines)) exit(1);
    }

    int i;
    for(i = *count; i > index; i--)
        (*lines)[i] = (*lines)[i - 1];

    (*lines)[index] = text;
    (*count)++;
}

void deleteLine(char ***lines, int *count, int index) {
    free((*lines)[index]);
    int i;
    for(i = index; i < *count - 1; i++)
        (*lines)[i] = (*lines)[i + 1];
    (*count)--;
}

void printAllLines(char **lines, int count) {
    int i;
    for(i = 0; i < count; i++)
        printf("%d: %s\n", i, lines[i]);
}

void shrinkToFit(char ***lines, int count) {
    *lines = realloc(*lines, count * sizeof(char*));
    if(!(*lines)) exit(1);
}

void freeAll(char ***lines, int *count) {
    int i;
    for(i = 0; i < *count; i++)
        free((*lines)[i]);
    free(*lines);
    *count = 0;
}

void saveToFile(char **lines, int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if(!fp) return;

    int i;
    for(i = 0; i < count; i++)
        fprintf(fp, "%s\n", lines[i]);

    fclose(fp);
}

void loadFromFile(char ***lines, int *count, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if(!fp) return;

    freeAll(lines, count);

    *capacity = 5;
    *lines = malloc((*capacity) * sizeof(char*));

    char buffer[1000];
    while(fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if(*count == *capacity) {
            *capacity *= 2;
            *lines = realloc(*lines, (*capacity) * sizeof(char*));
        }

        (*lines)[*count] = malloc(strlen(buffer) + 1);
        strcpy((*lines)[*count], buffer);
        (*count)++;
    }

    fclose(fp);
}

int main() {
    char **lines = NULL;
    int count = 0;
    int capacity = 5;

    lines = malloc(capacity * sizeof(char*));

    int choice;
    while(1) {
        printf("\n1. Add Line\n");
        printf("2. Insert Line\n");
        printf("3. Delete Line\n");
        printf("4. Print\n");
        printf("5. Shrink To Fit\n");
        printf("6. Save To File\n");
        printf("7. Load From File\n");
        printf("8. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();

        if(choice == 1) {
            printf("Enter text: ");
            char *text = readLine();
            insertLine(&lines, &count, &capacity, count, text);
        }
        else if(choice == 2) {
            int index;
            printf("Enter index: ");
            scanf("%d", &index);
            getchar();
            if(index < 0 || index > count) continue;
            printf("Enter text: ");
            char *text = readLine();
            insertLine(&lines, &count, &capacity, index, text);
        }
        else if(choice == 3) {
            int index;
            printf("Enter index: ");
            scanf("%d", &index);
            getchar();
            if(index < 0 || index >= count) continue;
            deleteLine(&lines, &count, index);
        }
        else if(choice == 4) {
            printAllLines(lines, count);
        }
        else if(choice == 5) {
            shrinkToFit(&lines, count);
        }
        else if(choice == 6) {
            saveToFile(lines, count, "save.txt");
        }
        else if(choice == 7) {
            loadFromFile(&lines, &count, &capacity, "save.txt");
        }
        else if(choice == 8) {
            freeAll(&lines, &count);
            break;
        }
    }

    return 0;
}
