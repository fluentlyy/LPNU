#include <stdio.h>
#include <string.h>

struct book
    {
        char author[100];
        char bookName[100];
        int bookDate;
        int bookPages;
        double bookPrice;
    };

void swap(struct book *a, struct book *b){
    struct book temp = *a;
    *a = *b;
    *b = temp;
}

void structTabulation(struct book arr[], int count){
    printf("--------------------------------------------------------------------------------\n");
    printf("%-22s | %-25s | %-6s | %-8s | %-10s\n", "Author", "Book Name", "Year", "Pages", "Price");
    printf("--------------------------------------------------------------------------------\n");
    

    for(int i = 0; i < count; i++){
        printf("%-22s | %-25s | %-6d | %-8d | %-10.2lf\n", 
            arr[i].author, arr[i].bookName, arr[i].bookDate, arr[i].bookPages, arr[i].bookPrice);
    }

    printf("--------------------------------------------------------------------------------\n");
}

int main(void){
    int booksCount;

    FILE *books = fopen("books.txt", "r");

    if(books == NULL){
        perror("Failed to open a file");
        return 0;
    }

    fscanf(books, "%d", &booksCount);
    struct book library[9];
    
    for(int i = 0; i < 9; i++){
        fscanf(books, "%s %s %d %d %lf", 
            library[i].author, library[i].bookName, &library[i].bookDate, &library[i].bookPages, &library[i].bookPrice);
    }

    strcpy(library[8].author, "iasdiasidia");
    strcpy(library[8].bookName, "asdasdasd");
    library[8].bookDate = 1999;
    library[8].bookPages = 122;
    library[8
    ].bookPrice = 123.0;


    fclose(books);

    printf("Table before sorting: \n");
    structTabulation(library, 9);

    printf("\n");

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9 - i - 1; j++){
            if(strcmp(library[j].author, library[j + 1].author) < 0){
                swap(&library[j], &library[j + 1]);
            }
        }
    }

    printf("Table after sorting: \n");
    structTabulation(library, 9);

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9 - i - 1; j++){
            if(library[j].bookDate < library[j + 1].bookDate){
                swap(&library[j], &library[j + 1]);
            }
        }
    }

    printf("Top 5 newest books from library: \n");
    for(int i = 0; i < 5; i++){
        printf("%d - %s %d\n", i + 1, library[i].bookName, library[i].bookDate);
    }

}
