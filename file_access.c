#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int choice, fd;
    char filename[100], buffer[1024], text[1024];

    while (1) {
        printf("\nFile System Operations:\n");
        printf("1. Create and Write File\n");
        printf("2. Read File\n");
        printf("3. Append to File\n");
        printf("4. Rename File\n");
        printf("5. Delete File\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume newline after scanf

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                scanf("%s", filename);
                fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd == -1) {
                    perror("Error creating file");
                    break;
                }
                printf("Enter text to write: ");
                getchar();
                fgets(text, sizeof(text), stdin);
                write(fd, text, sizeof(text));
                close(fd);
                printf("File created and written successfully.\n");
                break;

            case 2:
                printf("Enter filename to read: ");
                scanf("%s", filename);
                fd = open(filename, O_RDONLY);
                if (fd == -1) {
                    perror("Error opening file");
                    break;
                }
                read(fd, buffer, sizeof(buffer));
                printf("File contents:\n%s\n", buffer);
                close(fd);
                break;

            case 3:
                printf("Enter filename to append: ");
                scanf("%s", filename);
                fd = open(filename, O_WRONLY | O_APPEND);
                if (fd == -1) {
                    perror("Error opening file");
                    break;
                }
                printf("Enter text to append: ");
                getchar();
                fgets(text, sizeof(text), stdin);
                write(fd, text, sizeof(text));
                close(fd);
                printf("Text appended successfully.\n");
                break;

            case 4:
                {
                    char newname[100];
                    printf("Enter current filename: ");
                    scanf("%s", filename);
                    printf("Enter new filename: ");
                    scanf("%s", newname);
                    if (rename(filename, newname) == 0)
                        printf("File renamed successfully.\n");
                    else
                        perror("Error renaming file");
                }
                break;

            case 5:
                printf("Enter filename to delete: ");
                scanf("%s", filename);
                if (unlink(filename) == 0)
                    printf("File deleted successfully.\n");
                else
                    perror("Error deleting file");
                break;

            case 6:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}