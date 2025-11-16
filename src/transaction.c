#include "../include/member.h"
#include "../include/book.h"
#include "../include/transaction.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define MEMBER_FILE "../data/member.dat"
#define BOOK_FILE "../data/books.dat" //for adding data 


void issueBook(){
    printf("\n-----Issue Book-----\n");

    //member
    FILE *memberFile = fopen(MEMBER_FILE,"rb") ;
    if(!memberFile){
        printf("\nMember file not found\n");
        return;
    }


    bool memberFound =false;
    
    printf("Enter Member ID: ");
    int mId;
    scanf("%d",&mId);

    member m2;
    while(fread(&m2,sizeof(member),1,memberFile) == 1){
        if(mId == m2.id){
            memberFound=true;
            break;
        }
    }
    fclose(memberFile);
    if(!memberFound){
        printf("\nMember not Found\n");
        return;
    }

    //book
    FILE *bookFile = fopen(BOOK_FILE,"rb+") ;
    if(!bookFile){
        printf("\nBOOK file not found\n");
        return;
    }

    int bookFound =0; //0: not found, 1: found but not available 2: found and available

    printf("Enter ID of book to issue: ");
    int bId;
    scanf("%d",&bId);

    book b2;
    while(fread(&b2,sizeof(book),1,bookFile) == 1){
        if(bId == b2.id){

            bookFound=1;
            if(b2.count>0){
                bookFound=2;

                b2.count-=1;
                fseek(bookFile,-(long)sizeof(book),SEEK_CUR);
                fwrite(&b2,sizeof(book),1,bookFile);
            }
            break;
        }
    }

    fclose(bookFile);
    switch (bookFound)
    {
    case 0:
        printf("\nBook Not found\n");
        return;
        break;
    case 1:
        printf("\nNot in Stock\n");
        return;
        break;
    default:
        break;
    }


    if(m2.issuedNumber==10){
        printf("\n You have issued max books(%d)\n",m2.issuedNumber);
        return;
    }

    m2.booksIssued[m2.issuedNumber] = bId;
    m2.issuedNumber++;
    printf("\n Here have your book %d\n",bId);



    //change record in files
    member tempMember;
    FILE *memberFileUpdate = fopen(MEMBER_FILE,"rb+") ;
    while(fread(&tempMember,sizeof(member),1,memberFileUpdate) == 1){
        if(tempMember.id == mId){
            fseek(memberFileUpdate,-(long)sizeof(member),SEEK_CUR);
            fwrite(&m2, sizeof(member), 1, memberFileUpdate);
            break;
        }
    }
    fclose(memberFileUpdate);

    FILE *tFile = fopen(TRANSACTION_FILE,"ab") ;
    time_t now = time(NULL);
    transaction t;
    t.bookId=bId;
    t.memberId=mId;
    t.issueDate=now;
    t.returnDate=0;
    t.returned=0;
    t.fine=0.0;

    fwrite(&t,sizeof(transaction),1,tFile);

    fclose(tFile);



    
}


void viewTransactions(){
    FILE *tFile = fopen(TRANSACTION_FILE,"rb") ;
    transaction t;
     printf("\n------------------ All Transactions ------------------\n");
    printf("%-10s %-10s %-25s %-25s %-10s\n",
           "MemberID", "BookID", "Issue Date", "Return Date", "Fine");
    printf("--------------------------------------------------------\n");

    while(fread(&t,sizeof(transaction),1,tFile) ==1 ){
        char issueDateStr[26], returnDateStr[26];
        struct tm *tm_info;

        tm_info = localtime(&t.issueDate);  // converts into struct with property tm_sec,tm_min,etc
        strftime(issueDateStr, sizeof(issueDateStr), "%Y-%m-%d %H:%M:%S", tm_info); //format time 

        if (t.returnDate != 0) {
            tm_info = localtime(&t.returnDate);
            strftime(returnDateStr, sizeof(returnDateStr), "%Y-%m-%d %H:%M:%S", tm_info);
        } else {
            sprintf(returnDateStr, "Not Returned");
        }

        printf("%-10d %-10d %-25s %-25s %-10.2f\n",
               t.memberId, t.bookId, issueDateStr, returnDateStr, t.fine);
    }
    fclose(tFile);
}

void returnBook(){
    printf("\n-----Return Book-----\n");
    FILE *mFile = fopen(MEMBER_FILE,"rb+");
    if (!mFile){
        printf("\nMember File not Found\n");
        return;
    }
    
    int memberFound = 0; //0:notfound ,1: founf but no books issued ,2:found + has issued books
    
    printf("Enter Member ID: ");
    int mId;
    scanf("%d",&mId);

    member m2;
    while(fread(&m2,sizeof(member),1,mFile) == 1){
        if(mId == m2.id){
            memberFound=1;
            if(m2.issuedNumber>0){
                memberFound=2;
            }
            break;
        }
    }
    switch (memberFound)
    {
    case 0:
        printf("\nMember Not found\n");
        return;
        break;
    case 1:
        printf("\nNo issued Books\n");
        return;
        break;
    default:
        break;
    }

    //book
    FILE *bookFile = fopen(BOOK_FILE,"rb+") ;
    if(!bookFile){
        printf("\nBook file not found\n");
        return;
    }


    int bookFound =0; // 0:not found 1: bok not issued by member,2 :yay
    
    printf("Enter Book ID to return: ");
    int bId;
    scanf("%d",&bId);

    book b2;
    while(fread(&b2,sizeof(book),1,bookFile) == 1){
        if(bId == b2.id){
            bookFound=1;

            for(int i=0;i<m2.issuedNumber;i++){
                if(m2.booksIssued[i] == bId){
                    bookFound=2;
                    b2.count++;
                    
                    fseek(bookFile,-(long)sizeof(book),SEEK_CUR);
                    fwrite(&b2,sizeof(book),1,bookFile);
                    break;
                }
            }
            break;
        }
    }

    fclose(bookFile);

    switch (bookFound)
    {
    case 0:
        printf("\nSorry Book not found\n");
        return;
        break;
        
    case 1:
        printf("\n You didnt issue that book\n");
        return;
        break;
    default:
        break;
    }
        
    

    for(int i=0;i< m2.issuedNumber;i++ ){
        if (m2.booksIssued[i] == bId) {
            //left shift
            for (int j = i; j < m2.issuedNumber - 1; j++) {
                m2.booksIssued[j] = m2.booksIssued[j + 1];
            }
            m2.booksIssued[m2.issuedNumber - 1] = -1;
            m2.issuedNumber--;
            break;
        }   
    }
    member tempMember;
    rewind(mFile);
    while(fread(&tempMember,sizeof(member),1,mFile) == 1){
        printf("hi");
        if(tempMember.id == mId){

            fseek(mFile,-(long)sizeof(member),SEEK_CUR);
            printf("Before write: member %d had %d issued books, now %d\n", m2.id, m2.issuedNumber+1, m2.issuedNumber);
            fwrite(&m2, sizeof(member), 1, mFile);
            break;
        }
    }

    fclose(mFile);


    
    FILE *tFile = fopen(TRANSACTION_FILE,"rb+") ;
    transaction t;
    long pos;
    time_t now = time(NULL);
    int found = 0;
    while (fread(&t, sizeof(transaction), 1, tFile) == 1) {

        if (t.memberId == mId && t.bookId == bId && t.returned == 0) {
            found = 1;
            double days = difftime(now, t.issueDate) / (60 * 60 * 24); // convert seconds to days
            double fine = 0.0;

            if (days > 7) // First 7 days free
                fine = (days - 7) * 5.0; // ₹5 per extra day

            t.returnDate = now;
            t.fine = fine;
            t.returned = 1;

            fseek(tFile, -(long)sizeof(transaction), SEEK_CUR);
            fwrite(&t, sizeof(transaction), 1, tFile);
            break;
        }
    }

    fclose(tFile);

    if (found==1){
        printf("Fine due: %.2f\n", t.fine);
    }
    else{
        printf("No matching transaction found for this return.\n");
    }
    






} 

