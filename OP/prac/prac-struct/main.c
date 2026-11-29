#include <stdio.h>
#include <string.h>

struct Game
{
    char developer[50];
    char title[100];
    int releaseYear;
    double duration;
    double price;
};

void swap(struct Game *a, struct Game *b){
    struct Game temp = *a;
    *a = *b;
    *b = temp;
}

void structTabulation(struct Game arr[], int count){
    printf("--------------------------------------------------------------------------------\n");
    printf("%-22s | %-25s | %-6s | %-9s | %-10s\n", "Developer", "Game title", "Year", "Duration", "Price");
    printf("--------------------------------------------------------------------------------\n");
    

    for(int i = 0; i < count; i++){
        printf("%-22s | %-25s | %-6d | %-9f | %-10.2lf\n", 
            arr[i].developer, arr[i].title, arr[i].releaseYear, arr[i].duration, arr[i].price);
    }

    printf("--------------------------------------------------------------------------------\n");
}

int main(){
    int gameCount;

    FILE *gameFile = fopen("games.txt", "r");

    if(gameFile == NULL){
        perror("Failed to open a file");
        return 0;
    }

    fscanf(gameFile, "%d", &gameCount);

    struct Game library[gameCount];

    for(int i = 0; i < gameCount; i++){
        fscanf(gameFile, "%s %s %d %lf %lf", library[i].developer, library[i].title, &library[i].releaseYear, &library[i].duration, &library[i].price);
    }

    printf("Income data:\n");
    structTabulation(library, gameCount);

    for(int i = 0; i < gameCount; i++){
        for(int j = 0; j < gameCount - i - 1;j++){
            if(strcmp(library[j].developer, library[j + 1].developer) > 0){
                swap(&library[j], &library[j + 1]);
            }
        }
    }

    printf("\n");
    printf("Sorted developers A-Z:\n");
    structTabulation(library, gameCount);

    for(int i = 0; i < gameCount; i++){
        for(int j = 0; j < gameCount - i - 1;j++){
            if(library[j].duration < library[j + 1].duration){
                swap(&library[j], &library[j + 1]);
            }
        }
    }

    printf("Top 2 games by duration: \n");
    for(int i = 0; i < 2; i++){
        printf("%d - %s, duration: %lf\n", i + 1, library[i].title, library[i].duration);
    }

    return 0;
}