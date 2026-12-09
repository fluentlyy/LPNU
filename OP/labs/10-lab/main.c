#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    char author[100];
    char bookName[100];
    int bookDate;
    int bookPages;
    double bookPrice;
};

struct Node {
    struct Book bookInfo;
    struct Node *next;
};

void insertNode(struct Node **ppHead, struct Book nodeBook){
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

    if(!newNode){
        printf("Error\n");
        return;
    }
    
    newNode->bookInfo = nodeBook;
    newNode->next = NULL;

    if(*ppHead == NULL || strcmp(newNode->bookInfo.bookName, (*ppHead)->bookInfo.bookName) < 0){
        newNode->next = *ppHead;
        *ppHead = newNode;
    }else{
        struct Node *curr = *ppHead;
        while(curr->next != NULL && strcmp(curr->next->bookInfo.bookName, newNode->bookInfo.bookName) < 0){
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

void printNodesInfo(struct Node **ppHead){
    struct Node *curr = *ppHead;

    printf("--------------------------------------------------------------------------------\n");
    printf("%-22s | %-25s | %-6s | %-8s | %-10s\n", "Author", "Book Name", "Year", "Pages", "Price");
    printf("--------------------------------------------------------------------------------\n");
    
    while(curr != NULL){
        printf("%-22s | %-25s | %-6d | %-8d | %-10.2lf\n", 
            curr->bookInfo.author, curr->bookInfo.bookName, curr->bookInfo.bookDate, curr->bookInfo.bookPages, curr->bookInfo.bookPrice);

    curr = curr->next;
    }
        
    printf("--------------------------------------------------------------------------------\n");
}

void delLetterD(struct Node **ppHead){

    while(*ppHead != NULL && (*ppHead)->bookInfo.bookName[0] == 'D'){
        struct Node *tmp = *ppHead;
        *ppHead = tmp->next;
        free(tmp);
    }

    struct Node *curr = *ppHead;
    while(curr != NULL){
        if(curr->next != NULL && curr->next->bookInfo.bookName[0] == 'D'){
            struct Node *tmp = curr->next;
            curr->next = tmp->next;
            free(tmp);
        }else{
            curr = curr->next;
        }
    }
}

int main(){

    struct Node *pHead = NULL;
    
    FILE *pFile = fopen("books.txt", "r");

    if(pFile == NULL){
        perror("Failed to open a file");
        return 0;
    }

    int bookCount = 0;
    fscanf(pFile, "%d", &bookCount);

    int starterCount = 0;
    struct Book library[bookCount];

    printf("Enter a starter amount of books(1 - %d): ", bookCount);
    scanf("%d", &starterCount);

    for(int i = 0; i < bookCount; i++){
        fscanf(pFile, "%s %s %d %d %lf", library[i].author, library[i].bookName, &library[i].bookDate, &library[i].bookPages, &library[i].bookPrice);
    }

    for(int i = 0; i < starterCount; i++){
        insertNode(&pHead, library[i]);
    }

    printf("Initial list of books:\n");
    printNodesInfo(&pHead);

    printf("Catalog:\n");
    for(int i = starterCount; i < bookCount; i++){
        printf("%d %s %s %d %d %lf\n", i + 1, library[i].author, library[i].bookName, library[i].bookDate, library[i].bookPages, library[i].bookPrice);
    }

    while(1){
        int bookIndex;
        printf("Enter the number of book to add to node list (0 to exit | -1 to delete books letter D): ");
        scanf("%d", &bookIndex);

        if(bookIndex == 0){
            break;
        }

        if(bookIndex == -1){
            delLetterD(&pHead);
            printNodesInfo(&pHead);
        }

        if(bookIndex < 1 || bookIndex > bookCount){
            if(bookIndex == -1){
                continue;
            }
            printf("Invalid book number. Please try again.\n");
            continue;
        }

        

        insertNode(&pHead, library[bookIndex - 1]);
        printf("Book added to the list.\n");
        printNodesInfo(&pHead);
    }


    return 0;
}