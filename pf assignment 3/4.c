#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    int popularity;
    int lastAccess; 
} Book;

typedef struct {
    Book *books;
    int size;
    int capacity;
    int counter; 
} Shelf;

Shelf createShelf(int capacity) {
    Shelf shelf;
    shelf.books = (Book*)malloc(capacity * sizeof(Book));
    if (!shelf.books) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    shelf.size = 0;
    shelf.capacity = capacity;
    shelf.counter = 0;
    return shelf;
}

int findBook(Shelf *shelf, int id) {
    for (int i = 0; i < shelf->size; i++) {
        if (shelf->books[i].id == id) return i;
    }
    return -1;
}

void addBook(Shelf *shelf, int id, int popularity) {
    int idx = findBook(shelf, id);

    if (idx != -1) {
        shelf->books[idx].popularity = popularity;
        shelf->books[idx].lastAccess = ++shelf->counter;
        return;
    }

    if (shelf->size == shelf->capacity) {
        int lraIndex = 0;
        int minAccess = shelf->books[0].lastAccess;
        for (int i = 1; i < shelf->size; i++) {
            if (shelf->books[i].lastAccess < minAccess) {
                minAccess = shelf->books[i].lastAccess;
                lraIndex = i;
            }
        }
        for (int i = lraIndex; i < shelf->size - 1; i++) {
            shelf->books[i] = shelf->books[i + 1];
        }
        shelf->size--;
    }

    shelf->books[shelf->size].id = id;
    shelf->books[shelf->size].popularity = popularity;
    shelf->books[shelf->size].lastAccess = ++shelf->counter;
    shelf->size++;
}

int accessBook(Shelf *shelf, int id) {
    int idx = findBook(shelf, id);
    if (idx == -1) return -1;
    shelf->books[idx].lastAccess = ++shelf->counter;
    return shelf->books[idx].popularity;
}

void freeShelf(Shelf *shelf) {
    free(shelf->books);
}

int main() {
    int capacity, Q;
    scanf("%d %d", &capacity, &Q);
    Shelf shelf = createShelf(capacity);

    for (int i = 0; i < Q; i++) {
        char op[10];
        scanf("%s", op);

        if (strcmp(op, "ADD") == 0) {
            int id, popularity;
            scanf("%d %d", &id, &popularity);
            addBook(&shelf, id, popularity);
        } else if (strcmp(op, "ACCESS") == 0) {
            int id;
            scanf("%d", &id);
            int result = accessBook(&shelf, id);
            printf("%d\n", result);
        }
    }

    freeShelf(&shelf);
    return 0;
}