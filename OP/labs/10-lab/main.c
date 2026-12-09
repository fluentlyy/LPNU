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
    printf("Enter a starter amount of books(1 - 4): ");
    scanf("%d", &starterCount);

    for(int i = 0; i < starterCount; i++){
        struct Book exampleBook;
        fscanf(pFile, "%s %s %d %d %lf", exampleBook.author, exampleBook.bookName, &exampleBook.bookDate, &exampleBook.bookPages, &exampleBook.bookPrice);
        insertNode(&pHead, exampleBook);
    }

    printNodesInfo(&pHead);
    

    return 0;
}