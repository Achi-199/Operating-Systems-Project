#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define MAX_NAME 128
#define MAX_POEM 256
#define FILE_NAME "bunnies.txt"
#define MAX_BUNNIES 128

typedef struct
{
   char name[MAX_NAME];
   char poem[MAX_POEM];
   int eggs;
} Bunny;

void addNewBunny()
{
   FILE *file = fopen(FILE_NAME, "a");
   if (!file)
   {
      perror("Error opening the file for appending");
      return;
   }

   Bunny b;
   printf("Enter bunny name: ");
   getchar();
   fgets(b.name, MAX_NAME, stdin);
   b.name[strcspn(b.name, "\n")] = 0;

   printf("Enter watering poem: ");
   fgets(b.poem, MAX_POEM, stdin);
   b.poem[strcspn(b.poem, "\n")] = 0;

   b.eggs = 0;

   fprintf(file, "%s|%s|%d\n", b.name, b.poem, b.eggs);
   fclose(file);
   printf("Bunny has been registered successfully!\n");
}

void showAllBunnies()
{
   FILE *file = fopen(FILE_NAME, "r");
   if (!file)
   {
      perror("Error opening the file");
      return;
   }

   Bunny b;
   char line[512];
   printf("\nAll Registered Bunnies:\n");
   printf("-----------------------------\n");
   while (fgets(line, sizeof(line), file))
   {
      sscanf(line, "%[^|]|%[^|]|%d", b.name, b.poem, &b.eggs);
      printf("Name: %s\nPoem: %s\nEggs: %d\n\n", b.name, b.poem, b.eggs);
   }
   fclose(file);
}

void editBunny()
{
   FILE *file = fopen(FILE_NAME, "r");
   if (!file)
   {
      perror("Error opening the file");
      return;
   }

   Bunny list[128];
   int bunnyCount = 0;
   char line[512];

   while (fgets(line, sizeof(line), file))
   {
      sscanf(line, "%[^|]|%[^|]|%d", list[bunnyCount].name, list[bunnyCount].poem, &list[bunnyCount].eggs);
      bunnyCount++;
   }
   fclose(file);

   char searchName[MAX_NAME];
   printf("Enter the bunny name you want to change: ");
   getchar();
   fgets(searchName, MAX_NAME, stdin);
   searchName[strcspn(searchName, "\n")] = 0;

   int found = 0;
   for (int i = 0; i < bunnyCount; i++)
   {
      if (strcmp(list[i].name, searchName) == 0)
      {
         found = 1;
         printf("Enter new name (or you can press Enter to keep '%s'): ", list[i].name);
         char newName[MAX_NAME];
         fgets(newName, MAX_NAME, stdin);
         if (newName[0] != '\n')
         {
            newName[strcspn(newName, "\n")] = 0;
            strcpy(list[i].name, newName);
         }

         printf("Enter new poem (or you can press Enter to keep the current one): ");
         char newPoem[MAX_POEM];
         fgets(newPoem, MAX_POEM, stdin);
         if (newPoem[0] != '\n')
         {
            newPoem[strcspn(newPoem, "\n")] = 0;
            strcpy(list[i].poem, newPoem);
         }
         break;
      }
   }

   if (!found)
   {
      printf("Bunny not found.\n");
      return;
   }

   file = fopen(FILE_NAME, "w");
   for (int i = 0; i < bunnyCount; i++)
   {
      fprintf(file, "%s|%s|%d\n", list[i].name, list[i].poem, list[i].eggs);
   }
   fclose(file);
   printf("Bunny has been edited successfully.\n");
}

void removeBunny()
{
   FILE *file = fopen(FILE_NAME, "r");
   if (!file)
   {
      perror("Error opening the file");
      return;
   }

   Bunny list[128];
   int bunnyCount = 0;
   char line[512];

   while (fgets(line, sizeof(line), file))
   {
      sscanf(line, "%[^|]|%[^|]|%d", list[bunnyCount].name, list[bunnyCount].poem, &list[bunnyCount].eggs);
      bunnyCount++;
   }
   fclose(file);

   char searchName[MAX_NAME];
   printf("Enter bunny name you want to remove: ");
   getchar();
   fgets(searchName, MAX_NAME, stdin);
   searchName[strcspn(searchName, "\n")] = 0;

   int found = 0;
   FILE *out = fopen(FILE_NAME, "w");
   for (int i = 0; i < bunnyCount; i++)
   {
      if (strcmp(list[i].name, searchName) != 0)
      {
         fprintf(out, "%s|%s|%d\n", list[i].name, list[i].poem, list[i].eggs);
      }
      else
      {
         found = 1;
      }
   }
   fclose(out);

   if (found)
   {
      printf("Bunny has been removed successfully.\n");
   }
   else
   {
      printf("Bunny not found.\n");
   }
}

void giveRedEggs()
{
   FILE *file = fopen(FILE_NAME, "r");
   if (!file)
   {
      perror("Error opening the file");
      return;
   }

   Bunny list[128];
   int bunnyCount = 0;
   char line[512];

   while (fgets(line, sizeof(line), file))
   {
      sscanf(line, "%[^|]|%[^|]|%d", list[bunnyCount].name, list[bunnyCount].poem, &list[bunnyCount].eggs);
      bunnyCount++;
   }
   fclose(file);

   char searchName[MAX_NAME];
   printf("Enter the bunny name to add eggs to: ");
   getchar();
   fgets(searchName, MAX_NAME, stdin);
   searchName[strcspn(searchName, "\n")] = 0;

   int found = 0, addedEggs;
   for (int i = 0; i < bunnyCount; i++)
   {
      if (strcmp(list[i].name, searchName) == 0)
      {
         found = 1;
         printf("Enter the number of eggs to add: ");
         scanf("%d", &addedEggs);
         list[i].eggs += addedEggs;
         break;
      }
   }

   if (!found)
   {
      printf("Bunny not found.\n");
      return;
   }

   file = fopen(FILE_NAME, "w");
   for (int i = 0; i < bunnyCount; i++)
   {
      fprintf(file, "%s|%s|%d\n", list[i].name, list[i].poem, list[i].eggs);
   }
   fclose(file);
   printf("Eggs have been added successfully!\n");
}

void showWinner()
{
   FILE *file = fopen(FILE_NAME, "r");
   if (!file)
   {
      perror("Error opening the file");
      return;
   }

   Bunny b, winner;
   char line[512];
   int first = 1;

   while (fgets(line, sizeof(line), file))
   {
      sscanf(line, "%[^|]|%[^|]|%d", b.name, b.poem, &b.eggs);
      if (first || b.eggs > winner.eggs)
      {
         winner = b;
         first = 0;
      }
   }
   fclose(file);

   if (first)
   {
      printf("No bunnies were registered.\n");
   }
   else
   {
      printf("\nEaster Bunny King:\n");
      printf("Name: %s\nPoem: %s\nEggs: %d\n", winner.name, winner.poem, winner.eggs);
   }
}

// 2nd part

Bunny bunnies[MAX_BUNNIES];
int bunnyCount = 0;

void loadBunnies() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) return;
    char line[512];
    bunnyCount = 0;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%[^|]|%[^|]|%d", bunnies[bunnyCount].name, bunnies[bunnyCount].poem, &bunnies[bunnyCount].eggs);
        bunnyCount++;
    }
    fclose(file);
}

void saveBunnies() {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        perror("Error saving bunnies");
        return;
    }
    for (int i = 0; i < bunnyCount; i++) {
        fprintf(file, "%s|%s|%d\n", bunnies[i].name, bunnies[i].poem, bunnies[i].eggs);
    }
    fclose(file);
}

void signalChief(int sig) {
    printf("\n[Chief Bunny] Received signal from child process.\n");
}

void runWatering() {
    loadBunnies();
    if (bunnyCount == 0) {
        printf("No bunnies registered.\n");
        return;
    }

    int pipefd[2];
    pipe(pipefd);
    signal(SIGUSR1, signalChief);//if the parent process which is Chief Bunny, receives a SIGUSR1 signal, then run the function signalChief()

    pid_t pid = fork();
    if (pid == 0) { //fork() returns 0 in the child
        // Child process
        kill(getppid(), SIGUSR1);//kill() sends the SIGUSR1 signal to the parent
        close(pipefd[0]); // Close read end
        srand(time(NULL) ^ getpid());

        for (int i = 0; i < bunnyCount; i++) {
            printf("\n[Watering Bunny] %s says: %s\n", bunnies[i].name, bunnies[i].poem);
            int eggs = 1 + rand() % 20;
            printf("[Watering Bunny] Received %d red eggs.\n", eggs);
            write(pipefd[1], &eggs, sizeof(int));//sends egg count to parent
        }
        close(pipefd[1]);
        exit(0);
    } else {
        // Parent process
        close(pipefd[1]); // Close write end
        for (int i = 0; i < bunnyCount; i++) {
            int eggs;
            read(pipefd[0], &eggs, sizeof(int));
            bunnies[i].eggs += eggs;
        }
        close(pipefd[0]);
        wait(NULL);//pauses the parent until the child exits
        saveBunnies();

        int maxIndex = 0;
        for (int i = 1; i < bunnyCount; i++) {
            if (bunnies[i].eggs > bunnies[maxIndex].eggs) {
                maxIndex = i;
            }
        }

        printf("\n\nEaster Bunny King:\n");
        printf("Name: %s\nPoem: %s\nEggs: %d\n", bunnies[maxIndex].name, bunnies[maxIndex].poem, bunnies[maxIndex].eggs);
    }
}

int main() {
    int choice;

    do {
        printf("\n_Easter Bunny King Election_\n");
        printf("1. Add New Bunny\n");
        printf("2. View Registered Bunnies\n");
        printf("3. Edit Bunny Info\n");
        printf("4. Remove Bunny\n");
        printf("5. Add Red Eggs\n");
        printf("6. Show Easter Bunny King\n");
        printf("7. Start Easter Monday Watering\n");
        printf("0. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: addNewBunny(); break;
            case 2: showAllBunnies(); break;
            case 3: editBunny(); break;
            case 4: removeBunny(); break;
            case 5: giveRedEggs(); break;
            case 6: showWinner(); break;
            case 7: runWatering(); break;
            case 0: printf("End\n"); break;
            default: printf("Invalid option. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}

