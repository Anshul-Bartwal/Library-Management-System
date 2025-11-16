#include "../include/member.h"
#include "../include/book.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MEMBER_FILE "../data/member.dat"
#define BOOK_FILE "../data/books.dat" //for adding data 


void addMember(){

    printf("\n-----Add Member-----\n");
    FILE *pFile = fopen(MEMBER_FILE,"a+b"); 
    if(!pFile){
        printf("Error opening the file ");
        return;
    }

    rewind(pFile);//send the cursor to top of file instead of bottom that is when we open in append

    member m;
    printf("Enter Member ID: ");
    int tempId;
    scanf("%d",&tempId);

    bool exists=false;
    member m2;
    while(fread(&m2,sizeof(m2),1,pFile) == 1){
        if(m2.id == tempId){
            exists=true;
            break;

        }

    }
    if (exists){
        printf("User already exists");
        fclose(pFile);
        return;
    }

    

    getchar();
    printf("Enter Member Name: ");
    fgets(m.name,sizeof(m.name),stdin);
    m.name[strcspn(m.name,"\n")] = '\0'; //removes \n from word

    m.id=tempId;
    //no book i issued for a new guy
    for (int i = 0; i < 10; i++) {
        m.booksIssued[i] = -1;
    }
    m.issuedNumber=0;
    fseek(pFile,0,SEEK_END);
    fwrite(&m,sizeof(member),1,pFile);

    fclose(pFile);


    printf("\n-----Member Added Successfully-----\n");
}

int memberDetails(int id){ //it means if member is found return 1 else 0
    printf("\n-----Member Details-----\n");
    FILE *pFile = fopen(MEMBER_FILE,"rb");
    
    int searchId ;
    printf("Enter Member ID: ");
    scanf("%d",&searchId);
    member m;
    printf("\n%-5s %-25s %-10s","ID","Name", "Books Issued");
    printf("-------------------------------------------------------------\n");
    while(fread(&m,sizeof(member),1,pFile)==1){
        if(m.id == searchId){
            printf("\n-----Found Member-----\n");
            printf("\n%-5d %-25s %-10d\n",m.id,m.name, m.issuedNumber);

            fclose(pFile);
            return 1;
        }
    }
    printf("\nMember Not found\n");
    fclose(pFile);
    return 0;
}

void viewAll(){

    printf("\n-----Member Details-----\n");
    FILE *pFile = fopen(MEMBER_FILE,"rb");
    
    
    member m;
    printf("\n%-5s %-25s %-10s","ID","Name", "Books Issued");
    printf("\n-------------------------------------------------------------\n");
    while(fread(&m,sizeof(member),1,pFile)==1){
        printf("\n%-5d %-25s %-10d\n",m.id,m.name, m.issuedNumber);
    }
    fclose(pFile);
}


void issuedBooks(){
    printf("\n-----Issued Books-----\n");
    FILE *mFile = fopen(MEMBER_FILE,"rb");
    // FILE *bFile = fopen(BOOK_FILE,"rb");
    int searchId;
    printf("Enter Member ID: ");
    scanf("%d", &searchId);

    if(!mFile){
        printf("\nFile Not Found\n");
        return;
    }

    bool found=false;
    member m;
    while (fread(&m, sizeof(member), 1, mFile) == 1) {
        if (m.id == searchId) {
            found = true;
            break;
        }
    }

    if (!found){
        printf("\nMember not found\n");
        return;
    }

    fclose(mFile);

    if(m.issuedNumber==0){
        printf("\nNo issue book\n");
        return;
    }

    FILE *bFile = fopen(BOOK_FILE,"rb");

    if (!bFile) {
        printf("Error: Could not open book file.\n");
        return;
    }

    book b;

    printf("\nMember: %s (ID: %d)\n", m.name, m.id);
    printf("Books issued: %d\n\n", m.issuedNumber);
    printf("%-5s %-25s %-20s\n", "ID", "Title", "Author");
    printf("----------------------------------------------------\n");

    for(int i=0;i<m.issuedNumber;i++){
        rewind(bFile); // go back to start for each search

        while (fread(&b, sizeof(book), 1, bFile) == 1) {
            if (b.id == m.booksIssued[i]) {
                printf("%-5d %-25s %-20s\n", b.id, b.title, b.author);
                break;
            }

        }
    }

    fclose(bFile);
}


