#include <stdio.h>
#include <string.h>

typedef struct Book{
    int id;
    char title[100];
    char author[100];
    int is_available;
}Book;

Book Library[100];
int total_books = 0;

void saveBooks() {
    FILE *fp = fopen("library.txt", "w");
    
    for (int i = 0; i < total_books; i++) {
            fprintf(fp, "%d\n", Library[i].id);
            fprintf(fp, "%s\n", Library[i].title);
            fprintf(fp, "%s\n", Library[i].author);
            fprintf(fp, "%d\n", Library[i].is_available);
            fprintf(fp, "\n");
    }
    fclose(fp);
    
}

void loadBooks() {
    FILE *fp = fopen("library.txt", "r");
    
    if (fp != NULL) {
        total_books = 0;

        while (1) {
            if (fscanf(fp, "%d", &Library[total_books].id) != 1) {
                break;
            }
            
            fgetc(fp); 

            fscanf(fp, "%[^\n]", Library[total_books].title);
            fgetc(fp);

            fscanf(fp, "%[^\n]", Library[total_books].author);
            fgetc(fp);

            fscanf(fp, "%d", &Library[total_books].is_available);

            total_books++;
        }
        fclose(fp);
    }
}

void add_book(){
    if(total_books==100){
        printf("Sorry,The Library is full!\n");
        return;
    }

    printf("\nEnter the Book's ID: ");
    scanf("%d",&Library[total_books].id);
    getchar();

    printf("Enter the Title of the Book: ");
    scanf("%[^\n]",Library[total_books].title);
    getchar();

    printf("Enter the Author of the Book: ");
    scanf("%[^\n]",Library[total_books].author);

    Library[total_books].is_available = 1;
    total_books++;
    saveBooks();
    printf("Book added succesfully!");
}

void display_books(){
    printf("--------Total Books in Library--------\n");
    if(total_books==0){
        printf("\nThe Library is Empty!, No books added yet!\n");
        return;
    }

    for(int i= 0;i<total_books;i++){
        printf("Title: %s\n",Library[i].title);
        printf("Author: %s\n",Library[i].author);
        printf("ID: %d\n",Library[i].id);
        

        if(Library[i].is_available==1){
            printf("---------------------\n");
            printf("| STATUS: Available |\n");
            printf("---------------------\n");
        }
        else{
        printf("------------------\n");
        printf("| STATUS: Issued |\n");
        printf("------------------\n");
    }
    }
}

void issue_book(){
    int search_ID;
    int found = 0;
    printf("\nEnter the ID of the book: ");
    scanf("%d",&search_ID);

    for(int i = 0;i<total_books;i++){
        if(Library[i].id == search_ID){
            found = 1;
        

        if(Library[i].is_available==1){
            Library[i].is_available = 0;

            saveBooks();

            printf("The Book is Issued.\n");
        }
        else{
            printf("Sorry,The book is unavailable, as it is issued to someone else.\n");
        }
        break;
    }
    }
    
    if(found==0){
        printf("Book with ID: %d is not found.\n",search_ID);
    }
}

void return_book(){
    int search_ID;
    int found = 0;
    
    printf("Enter the ID of the Book you want to return: ");
    scanf("%d",&search_ID);

    for(int i = 0;i<total_books;i++){
        if(Library[i].id == search_ID){
            found = 1;
        
        Library[i].is_available = 1;

            saveBooks();

        printf("\nThe Book is Returned.");
        break;
        }
    }
    if(found==0){
        printf("\nINVALID Book ID.\n");
    }
}

int main(){
    int choice;

    loadBooks();

    while(1){
        printf("\n======= College Library System =======\n");
        printf("1. Add New Book\n");
        printf("2. View All Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1:
            add_book();
            break;
            case 2:
            display_books();
            break;
            case 3:
            issue_book();
            break;
            case 4:
            return_book();
            break;
            case 5:
            printf("Exiting...Thank You!\n");
            return 0;
            default:
            printf("Invalid choice! Please Try again...\n");
        }
    }
    
    return 0;
}

