#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// ------------------- Borrow Log (File) -------------------
void logBorrow(int bookID, char borrowerName[], char date[], int numCopies)
{
    FILE *fp = fopen("borrowed.txt", "a");
    if (!fp)
    {
        printf("Error opening borrow log file.\n");
        return;
    }

    fprintf(fp, "%d,%s,%s,%d copies\n", bookID, borrowerName, date, numCopies);
    fclose(fp);
}
void logReturn(int bookID, char borrowerName[], char date[], int numCopies)
{
    FILE *fp = fopen("returned.txt", "a");
    if (!fp)
    {
        printf("Error opening return log file.\n");
        return;
    }

    fprintf(fp, "%d,%s,%s,%d copies returned\n",
            bookID, borrowerName, date, numCopies);

    fclose(fp);
}


// ------------------- Linked List -------------------
struct Book
{
    int id;
    char title[100];
    char author[100];
    int copies;
    struct Book *next;
};

// Load books from file
void loadBooks(struct Book **head)
{
    FILE *fp = fopen("books.txt", "r");
    if (!fp)
    {
        printf("No existing book records found.\n");
        return;
    }

    struct Book temp;
    while (fscanf(fp, "%d,%99[^,],%99[^,],%d\n",
                  &temp.id, temp.title, temp.author, &temp.copies) == 4)
    {
        struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
        *newBook = temp;
        newBook->next = *head; // insert at head
        *head = newBook;
    }
    fclose(fp);
}

// Save books to file
void saveBooks(struct Book *head)
{
    FILE *fp = fopen("books.txt", "w");
    if (!fp)
    {
        printf("Error opening file to save data.\n");
        return;
    }

    struct Book *temp = head;
    while (temp)
    {
        fprintf(fp, "%d,%s,%s,%d\n",
                temp->id, temp->title, temp->author, temp->copies);
        temp = temp->next;
    }
    fclose(fp);
}

// Add book to linked list
void addBook(struct Book **head, int id, char title[], char author[], int copies)
{
    struct Book *newBook = (struct Book *)malloc(sizeof(struct Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->copies = copies;
    newBook->next = NULL;

    if (!*head)
    {
        *head = newBook;
        return;
    }

    struct Book *temp = *head;
    while (temp->next)
    {
        temp = temp->next;
    }
    temp->next = newBook;
}

// Display books
void displayBooks(struct Book *head)
{
    if (!head)
    {
        printf("No books available.\n");
        return;
    }

    printf("\n%-5s %-40s %-25s %-10s\n", "ID", "Title", "Author", "Copies");
    printf("-----------------------------------------------------------------------------\n");
    struct Book *temp = head;
    while (temp)
    {
        printf("%-5d %-40s %-25s %-10d\n", temp->id, temp->title, temp->author, temp->copies);
        temp = temp->next;
    }
}

// ------------------- Array Utilities -------------------
int countBooks(struct Book *head)
{
    int count = 0;
    while (head)
    {
        count++;
        head = head->next;
    }
    return count;
}

void copyToArray(struct Book *head, struct Book *arr[])
{
    int i = 0;
    while (head)
    {
        arr[i++] = head;
        head = head->next;
    }
}

void sortBooksByID(struct Book *arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j]->id > arr[j + 1]->id)
            {
                struct Book *t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

// ------------------- Binary Search Tree -------------------
struct BSTNode
{
    struct Book *book;
    struct BSTNode *left;
    struct BSTNode *right;
};

struct BSTNode *insertBST(struct BSTNode *root, struct Book *book)
{
    if (!root)
    {
        struct BSTNode *node = (struct BSTNode *)malloc(sizeof(struct BSTNode));
        node->book = book;
        node->left = node->right = NULL;
        return node;
    }
    if (book->id < root->book->id)
        root->left = insertBST(root->left, book);
    else
        root->right = insertBST(root->right, book);
    return root;
}

struct Book *searchBST(struct BSTNode *root, int id)
{
    if (!root)
        return NULL;
    if (root->book->id == id)
        return root->book;
    if (id < root->book->id)
        return searchBST(root->left, id);
    return searchBST(root->right, id);
}

// ------------------- Queue for Borrowed Books -------------------
struct QueueNode
{
    int bookID;
    struct QueueNode *next;
};

struct Queue
{
    struct QueueNode *front;
    struct QueueNode *rear;
};

void initQueue(struct Queue *q) { q->front = q->rear = NULL; }

void enqueue(struct Queue *q, int bookID)
{
    struct QueueNode *newNode = (struct QueueNode *)malloc(sizeof(struct QueueNode));
    newNode->bookID = bookID;
    newNode->next = NULL;
    if (!q->rear)
    {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

int dequeue(struct Queue *q)
{
    if (!q->front)
        return -1;
    struct QueueNode *temp = q->front;
    int id = temp->bookID;
    q->front = q->front->next;
    if (!q->front)
        q->rear = NULL;
    free(temp);
    return id;
}

void displayQueue(struct Queue *q)
{
    if (!q->front)
    {
        printf("No borrowed books.\n");
        return;
    }
    printf("Borrowed Book IDs: ");
    struct QueueNode *temp = q->front;
    while (temp)
    {
        printf("%d ", temp->bookID);
        temp = temp->next;
    }
    printf("\n");
}

// ------------------- Borrow & Return -------------------
void borrowBook(struct Book *head, struct Queue *q, int id, int numCopies)
{
    struct Book *b = head;
    while (b && b->id != id)
        b = b->next;

    if (!b)
    {
        printf("Book not found!\n");
        return;
    }

    if (b->copies < numCopies)
    {
        printf("Only %d copies available to borrow.\n", b->copies);
        return;
    }

    b->copies -= numCopies;

    char name[100], date[20];
    getchar();
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter borrow date (DD/MM/YYYY): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';

    // Queue update for each copy
    for (int i = 0; i < numCopies; i++)
        enqueue(q, id);

    // Log only ONCE!
    logBorrow(id, name, date,numCopies);

    printf("Successfully borrowed %d copies of '%s'\n", numCopies, b->title);
}

void returnBook(struct Book *head, struct Queue *q, int numCopies)
{
    char name[100], date[20];
    getchar();
    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter return date (DD/MM/YYYY): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';

    int lastBookID = -1;

    for (int i = 0; i < numCopies; i++)
    {
        int id = dequeue(q);
        if (id == -1)
        {
            printf("No more books in queue to return.\n");
            return;
        }

        lastBookID = id;

        struct Book *b = head;
        while (b && b->id != id)
            b = b->next;

        if (b)
        {
            b->copies++;
            printf("Book '%s' returned successfully!\n", b->title);
        }
    }

    if (lastBookID != -1)
        logReturn(lastBookID, name, date, numCopies);

    printf("Return recorded in returned.txt!\n");
}


// ------------------- Main Menu -------------------
int main()
{
    struct Book *head = NULL;
    struct BSTNode *bstRoot = NULL;
    struct Queue borrowed;
    initQueue(&borrowed);

    loadBooks(&head);
    struct Book *temp = head;
    while (temp)
    {
        bstRoot = insertBST(bstRoot, temp);
        temp = temp->next;
    }

    int choice;
    do
    {
        printf("\n===== SMART LIBRARY =====\n");
        printf("1. Display All Books\n");
        printf("2. Add New Book\n");
        printf("3. Search Book by ID (BST)\n");
        printf("4. Display Sorted Books by ID (Array)\n");
        printf("5. Borrow Book\n");
        printf("6. Return Book\n");
        printf("7. Display Borrowed Books\n");
        printf("8. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1)
            displayBooks(head);
        else if (choice == 2)
        {
            int id, copies;
            char title[100], author[100];
            printf("Enter ID: ");
            scanf("%d", &id);
            getchar();
            printf("Enter Title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;
            printf("Enter Author: ");
            fgets(author, sizeof(author), stdin);
            author[strcspn(author, "\n")] = 0;
            printf("Enter Copies: ");
            scanf("%d", &copies);
            addBook(&head, id, title, author, copies);
            bstRoot = insertBST(bstRoot, head); // new book inserted
            printf("Book added successfully!\n");
        }
        else if (choice == 3)
        {
            int id;
            printf("Enter Book ID to search: ");
            scanf("%d", &id);
            struct Book *found = searchBST(bstRoot, id);
            if (found)
                printf("Found: %s by %s (%d copies)\n", found->title, found->author, found->copies);
            else
                printf("Book not found!\n");
        }
        else if (choice == 4)
        {
            int n = countBooks(head);
            struct Book *arr[n];
            copyToArray(head, arr);
            sortBooksByID(arr, n);
            printf("\n%-5s %-40s %-25s %-10s\n", "ID", "Title", "Author", "Copies");
            printf("-----------------------------------------------------------------------------\n");
            for (int i = 0; i < n; i++)
                printf("%-5d %-40s %-25s %-10d\n", arr[i]->id, arr[i]->title, arr[i]->author, arr[i]->copies);
        }
        else if (choice == 5)
        {
            int id, numCopies;
            printf("Enter Book ID to borrow: ");
            scanf("%d", &id);
            printf("Enter number of copies to borrow: ");
            scanf("%d", &numCopies);
            borrowBook(head, &borrowed, id, numCopies);
        }

        else if (choice == 6)
        {
            int numCopies;
            printf("Enter number of copies to return: ");
            scanf("%d", &numCopies);
            returnBook(head, &borrowed, numCopies);
        }

        else if (choice == 7)
            displayQueue(&borrowed);
        else if (choice == 8)
        {
            saveBooks(head);
            printf("Data saved. Exiting...\n");
        }
        else
            printf("Invalid choice.\n");

    } while (choice != 8);

    return 0;
}