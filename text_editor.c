#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <direct.h>
    #define mkdir(path, mode) _mkdir(path)
#else
    #include <unistd.h>
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

#include <errno.h>

#define MAX_LINES 2000
#define MAX_LEN 2048

char *lines[MAX_LINES];
int line_count = 0;
char save_directory[512] = "./";

void text_editor();
void create_file_directory();
void clear_editor();
void edit_line();

int main() {
    int choice;
    char input[100];

    while (1) {
        printf("\n====================\n");
        printf("       MY APP\n");
        printf("====================\n");
        printf("Current Save Directory: %s\n", save_directory);
        printf("1. Create Save Folder\n");
        printf("2. Text Editor\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                create_file_directory();
                break;
            case 2:
                text_editor();
                break;
            case 3:
                printf("Exiting...\n");
                clear_editor();
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}

void create_file_directory() {
    printf("Enter folder name to create inside current directory: ");
    fgets(save_directory, sizeof(save_directory), stdin);
    save_directory[strcspn(save_directory, "\n")] = 0;

    if (mkdir(save_directory, 0777) == 0) {
        printf("Folder '%s' created successfully.\n", save_directory);
    } else if (errno == EEXIST) {
        printf("Folder '%s' already exists.\n", save_directory);
    } else {
        printf("Failed to create folder. Using default directory './'\n");
        strcpy(save_directory, "./");
    }
}

void clear_editor() {
    for (int i = 0; i < line_count; ++i) {
        free(lines[i]);
    }
    line_count = 0;
}

void edit_line() {
    char input[100], new_word[100];
    if (line_count == 0) {
        printf("Editor is empty! Nothing to edit.\n");
        return;
    }

    printf("Enter line number to edit: ");
    fgets(input, sizeof(input), stdin);
    int edit;
    if (sscanf(input, "%d", &edit) != 1 || edit < 1 || edit > line_count) {
        printf("Invalid line number.\n");
        return;
    }

    char *line = strdup(lines[edit - 1]);
    line[strcspn(line, "\n")] = 0;

    printf("\n1. Edit entire line\n2. Edit a specific word\nChoose option: ");
    fgets(input, sizeof(input), stdin);
    int mode;
    if (sscanf(input, "%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Invalid option.\n");
        free(line);
        return;
    }

    if (mode == 1) {
        printf("Enter new line content: ");
        fgets(new_word, sizeof(new_word), stdin);
        new_word[strcspn(new_word, "\n")] = 0;
        snprintf(line, MAX_LEN, "%s", new_word);
    } else {
        char *words[MAX_LEN];
        int word_count = 0;
        char *token = strtok(line, " ");
        while (token && word_count < MAX_LEN) {
            words[word_count++] = token;
            token = strtok(NULL, " ");
        }

        if (word_count == 0) {
            printf("Nothing to edit in this line.\n");
            free(line);
            return;
        }

        printf("Words in line:\n");
        for (int i = 0; i < word_count; i++) {
            printf("%d: %s\n", i + 1, words[i]);
        }

        printf("Enter word number to edit: ");
        fgets(input, sizeof(input), stdin);
        int word_index;
        if (sscanf(input, "%d", &word_index) != 1 || word_index < 1 || word_index > word_count) {
            printf("Invalid word number.\n");
            free(line);
            return;
        }

        printf("Enter new word: ");
        fgets(new_word, sizeof(new_word), stdin);
        new_word[strcspn(new_word, "\n")] = 0;
        words[word_index - 1] = new_word;

        line[0] = '\0';
        for (int i = 0; i < word_count; i++) {
            strcat(line, words[i]);
            if (i < word_count - 1) strcat(line, " ");
        }
    }

    strcat(line, "\n");
    free(lines[edit - 1]);
    lines[edit - 1] = strdup(line);
    printf("Line updated successfully.\n");
    free(line);
}

void text_editor() {
    int option;
    char temp[MAX_LEN];
    char input[100];

    while (1) {
        printf("\n--- TEXT EDITOR ---\n");
        printf("1. View Content\n");
        printf("2. Add Line\n");
        printf("3. Edit Line\n");
        printf("4. Delete Line\n");
        printf("5. Save to File\n");
        printf("6. Create & Save File\n");
        printf("7. Go Back to Main Menu\n");
        printf("Choose option: ");

        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &option) != 1) {
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (option) {
            case 1:
                printf("\n--- CONTENT ---\n");
                if (line_count == 0) {
                    printf("(Empty)\n");
                } else {
                    for (int i = 0; i < line_count; i++) {
                        printf("%d: %s", i + 1, lines[i]);
                    }
                }
                break;

            case 2:
                if (line_count >= MAX_LINES) {
                    printf("Maximum lines reached.\n");
                    break;
                }
                printf("Enter new line: ");
                fgets(temp, MAX_LEN, stdin);
                lines[line_count++] = strdup(temp);
                break;

            case 3:
                edit_line();
                break;

            case 4:
                if (line_count == 0) {
                    printf("Editor is empty! Nothing to delete.\n");
                    break;
                }
                printf("Enter line number to delete: ");
                fgets(input, sizeof(input), stdin);
                int del;
                if (sscanf(input, "%d", &del) != 1 || del < 1 || del > line_count) {
                    printf("Invalid line number.\n");
                    break;
                }
                free(lines[del - 1]);
                for (int i = del - 1; i < line_count - 1; i++) {
                    lines[i] = lines[i + 1];
                }
                line_count--;
                break;

            case 5: {
                if (line_count == 0) {
                    printf("Editor is empty. Nothing to save.\n");
                    break;
                }
                char fname[100], full_path[600];
                printf("Enter filename to save: ");
                fgets(fname, sizeof(fname), stdin);
                fname[strcspn(fname, "\n")] = 0;
                snprintf(full_path, sizeof(full_path), "%s/%s.txt", save_directory, fname);
                FILE *fp = fopen(full_path, "w");
                if (!fp) {
                    printf("Error saving file to %s\n", full_path);
                    break;
                }
                for (int i = 0; i < line_count; i++) {
                    fputs(lines[i], fp);
                }
                fclose(fp);
                printf("Saved to %s\n", full_path);
                break;
            }

            case 6: {
                clear_editor();
                printf("Creating new file... Start typing (type 'END' on a new line to finish):\n");
                while (line_count < MAX_LINES) {
                    fgets(temp, MAX_LEN, stdin);
                    if (strncmp(temp, "END", 3) == 0)
                        break;
                    lines[line_count++] = strdup(temp);
                }
                option = 5; // Save immediately
                continue;
            }

            case 7:
                return;

            default:
                printf("Invalid choice.\n");
        }
    }
}