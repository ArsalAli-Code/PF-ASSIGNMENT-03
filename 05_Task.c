#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4
#define MAX_LINE_LENGTH 1024

void insertLine(char ***lines, int *numLines, int *capacity, int index, const char *text)
{
    if (*numLines >= *capacity)
    {
        char **temp = realloc(*lines, (*capacity) * 2 * sizeof(char *));
        if (!temp)
        {
            printf("Memory allocation failed\n");
            exit(1);
        }
        *lines = temp;
        *capacity *= 2;
    }
    if (index < 0) index = 0;
    if (index > *numLines) index = *numLines;
    for (int i = *numLines; i > index; i--)
        (*lines)[i] = (*lines)[i - 1];
    (*lines)[index] = malloc(strlen(text) + 1);
    if (!(*lines)[index])
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strcpy((*lines)[index], text);
    (*numLines)++;
}

void deleteLine(char ***lines, int *numLines, int index)
{
    if (index < 0 || index >= *numLines)
    {
        printf("Invalid line number\n");
        return;
    }
    free((*lines)[index]);
    for (int i = index; i < *numLines - 1; i++)
        (*lines)[i] = (*lines)[i + 1];
    (*numLines)--;
}

void printAllLines(char **lines, int numLines)
{
    for (int i = 0; i < numLines; i++)
        printf("%d: %s\n", i + 1, lines[i]);
}

void freeAll(char **lines, int numLines)
{
    for (int i = 0; i < numLines; i++)
        free(lines[i]);
    free(lines);
}

void shrinkToFit(char ***lines, int numLines, int *capacity)
{
    char **temp = realloc(*lines, numLines * sizeof(char *));
    if (!temp && numLines > 0)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    *lines = temp;
    *capacity = numLines;
}

void saveToFile(char **lines, int numLines, const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        printf("Failed to open file for writing\n");
        return;
    }
    for (int i = 0; i < numLines; i++)
        fprintf(fp, "%s\n", lines[i]);
    fclose(fp);
}

void loadFromFile(char ***lines, int *numLines, int *capacity, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("Failed to open file for reading\n");
        return;
    }
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp))
    {
        buffer[strcspn(buffer, "\n")] = 0;
        insertLine(lines, numLines, capacity, *numLines, buffer);
    }
    fclose(fp);
}

int main()
{
    char **lines = malloc(INITIAL_CAPACITY * sizeof(char *));
    if (!lines)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }
    int numLines = 0;
    int capacity = INITIAL_CAPACITY;
    int choice;

    while (1)
    {
        printf("\n1-Insert \n2-Delete \n3-Print \n4-ShrinkToFit \n5-Save \n6-Load \n7-Exit\n\nEnter Choice: ");
        scanf("%d", &choice);
        getchar();
        if (choice == 1)
        {
            int index;
            char buffer[MAX_LINE_LENGTH];
            printf("Enter line number to insert: ");
            scanf("%d", &index);
            getchar();
            printf("Enter text: ");
            fgets(buffer, MAX_LINE_LENGTH, stdin);
            buffer[strcspn(buffer, "\n")] = 0;
            insertLine(&lines, &numLines, &capacity, index - 1, buffer);
        }
        else if (choice == 2)
        {
            int index;
            printf("Enter line number to delete: ");
            scanf("%d", &index);
            deleteLine(&lines, &numLines, index - 1);
        }
        else if (choice == 3)
        {
            printAllLines(lines, numLines);
        }
        else if (choice == 4)
        {
            shrinkToFit(&lines, numLines, &capacity);
            printf("Shrunk array to fit %d lines\n", numLines);
        }
        else if (choice == 5)
        {
            char filename[100];
            printf("Enter filename to save: ");
            scanf("%s", filename);
            saveToFile(lines, numLines, filename);
        }
        else if (choice == 6)
        {
            char filename[100];
            printf("Enter filename to load: ");
            scanf("%s", filename);
            loadFromFile(&lines, &numLines, &capacity, filename);
        }
        else if (choice == 7)
        {
            break;
        }
        else
        {
            printf("Invalid choice\n");
        }
    }

    freeAll(lines, numLines);
    return 0;
}