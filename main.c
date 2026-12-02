#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    int id;
    char title[100];
    char author[100];
    char genre[50];
    int year;
    double price;
    Date date_added;
    int available; /* 1 = Available, 0 = Borrowed */
} Book;

void input_book(Book *b, int id) {
    Book temp;
    temp.id = id;

    printf("Title: ");
    scanf(" %99[^\n]", temp.title);

    printf("Author: ");
    scanf(" %99[^\n]", temp.author);

    printf("Genre: ");
    scanf(" %49[^\n]", temp.genre);

    printf("Publication year: ");
    scanf("%d", &temp.year);

    printf("Price: ");
    scanf("%lf", &temp.price);

    printf("Date added (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &temp.date_added.year, &temp.date_added.month, &temp.date_added.day);

    printf("Available (1 = Yes, 0 = No): ");
    scanf("%d", &temp.available);

    *b = temp;
}

void print_header(void) {
    printf("\n%-4s %-4s %-26s %-18s %-12s %-6s %-8s %-11s %-10s\n",
           "Idx", "ID", "Title", "Author", "Genre", "Year", "Price", "Date Added", "Status");
    printf("---------------------------------------------------------------------------------------------------------\n");
}

void print_book(Book b, int index) {
    printf("%-4d %-4d %-26.26s %-18.18s %-12.12s %-6d $%-7.2f %04d-%02d-%02d  %-10s\n",
           index + 1,
           b.id,
           b.title,
           b.author,
           b.genre,
           b.year,
           b.price,
           b.date_added.year,
           b.date_added.month,
           b.date_added.day,
           b.available ? "Available" : "Borrowed");
}

void display_books(Book books[], int count) {
    if (count == 0) {
        printf("\nThe library is empty.\n");
        return;
    }

    print_header();
    for (int i = 0; i < count; i++) {
        print_book(books[i], i);
    }
    printf("Total books: %d\n", count);
}

int find_by_id(Book books[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

int choose_index(Book books[], int count) {
    if (count == 0) {
        printf("\nThe library is empty.\n");
        return -1;
    }

    int mode;
    printf("Select by: 1. ID  2. Index (1-%d): ", count);
    scanf("%d", &mode);

    if (mode == 1) {
        int id;
        printf("Enter ID: ");
        scanf("%d", &id);
        int idx = find_by_id(books, count, id);
        if (idx == -1) {
            printf("Book with ID %d not found.\n", id);
        }
        return idx;
    } else {
        int idx;
        printf("Enter index (1-%d): ", count);
        scanf("%d", &idx);
        if (idx < 1 || idx > count) {
            printf("Invalid index.\n");
            return -1;
        }
        return idx - 1;
    }
}

Book *add_one_book(Book *books, int *count, int *next_id) {
    Book *tmp = realloc(books, (*count + 1) * sizeof(Book));
    if (tmp == NULL) {
        printf("Memory allocation error!\n");
        return books;
    }
    books = tmp;

    printf("\n--- Add Book ---\n");
    input_book(&books[*count], *next_id);
    (*count)++;
    (*next_id)++;
    printf("Book added!\n");

    return books;
}

Book *read_from_keyboard(Book *books, int *count, int *next_id) {
    int n;
    printf("\nHow many books to enter? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nBook %d of %d:\n", i + 1, n);
        Book *tmp = realloc(books, (*count + 1) * sizeof(Book));
        if (tmp == NULL) {
            printf("Memory allocation error!\n");
            return books;
        }
        books = tmp;

        input_book(&books[*count], *next_id);
        (*count)++;
        (*next_id)++;
    }

    printf("Entered %d book(s).\n", n);
    return books;
}

Book *load_from_file(Book *books, int *count, int *next_id) {
    char filename[100];
    printf("\nEnter filename (e.g. books.txt): ");
    scanf(" %99[^\n]", filename);

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Cannot open file '%s'.\n", filename);
        return books;
    }

    free(books);
    books = NULL;
    *count = 0;
    *next_id = 1;

    Book temp;
    while (fscanf(fp, "%d|%99[^|]|%99[^|]|%49[^|]|%d|%lf|%d-%d-%d|%d\n",
                  &temp.id,
                  temp.title,
                  temp.author,
                  temp.genre,
                  &temp.year,
                  &temp.price,
                  &temp.date_added.year,
                  &temp.date_added.month,
                  &temp.date_added.day,
                  &temp.available) == 10) {
        Book *tmp = realloc(books, (*count + 1) * sizeof(Book));
        if (tmp == NULL) {
            printf("Memory allocation error!\n");
            fclose(fp);
            return books;
        }
        books = tmp;
        books[*count] = temp;
        (*count)++;

        if (temp.id >= *next_id) {
            *next_id = temp.id + 1;
        }
    }

    fclose(fp);
    printf("Loaded %d book(s) from '%s'.\n", *count, filename);
    return books;
}

void save_to_file(Book books[], int count) {
    char filename[100];
    printf("\nEnter filename to save (e.g. books.txt): ");
    scanf(" %99[^\n]", filename);

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Cannot open file '%s' for writing.\n", filename);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%s|%d|%.2f|%04d-%02d-%02d|%d\n",
                books[i].id,
                books[i].title,
                books[i].author,
                books[i].genre,
                books[i].year,
                books[i].price,
                books[i].date_added.year,
                books[i].date_added.month,
                books[i].date_added.day,
                books[i].available);
    }

    fclose(fp);
    printf("Saved %d book(s) to '%s'.\n", count, filename);
}

void modify_book(Book books[], int count) {
    int idx = choose_index(books, count);
    if (idx == -1) {
        return;
    }

    printf("\n--- Enter New Data for Book ID %d ---\n", books[idx].id);
    input_book(&books[idx], books[idx].id);
    printf("Book updated!\n");
}

Book *delete_book(Book *books, int *count) {
    int idx = choose_index(books, *count);
    if (idx == -1) {
        return books;
    }

    for (int i = idx; i < *count - 1; i++) {
        books[i] = books[i + 1];
    }
    (*count)--;

    if (*count == 0) {
        free(books);
        books = NULL;
    } else {
        Book *tmp = realloc(books, (*count) * sizeof(Book));
        if (tmp != NULL) {
            books = tmp;
        }
    }

    printf("Book deleted!\n");
    return books;
}

int compare_books(Book a, Book b, int criterion) {
    if (criterion == 1) {
        return strcmp(a.title, b.title);
    }
    if (criterion == 2) {
        if (a.date_added.year != b.date_added.year) {
            return a.date_added.year - b.date_added.year;
        }
        if (a.date_added.month != b.date_added.month) {
            return a.date_added.month - b.date_added.month;
        }
        return a.date_added.day - b.date_added.day;
    }
    if (criterion == 3) {
        return a.year - b.year;
    }
    if (criterion == 4) {
        if (a.price < b.price) return -1;
        if (a.price > b.price) return 1;
        return 0;
    }
    return a.id - b.id;
}

void sort_books(Book books[], int count) {
    if (count < 2) {
        printf("\nNeed at least 2 books to sort.\n");
        return;
    }

    int criterion, order;
    printf("\nSort by:\n");
    printf("  1. Title\n");
    printf("  2. Date added\n");
    printf("  3. Publication year\n");
    printf("  4. Price\n");
    printf("  5. ID\n");
    printf("Choice: ");
    scanf("%d", &criterion);

    printf("Order (1 = Ascending, 2 = Descending): ");
    scanf("%d", &order);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int cmp = compare_books(books[j], books[j + 1], criterion);
            if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("Sorted!\n");
    display_books(books, count);
}

void filter_books(Book books[], int count) {
    if (count == 0) {
        printf("\nThe library is empty.\n");
        return;
    }

    int criterion;
    printf("\nFilter by:\n");
    printf("  1. Title\n");
    printf("  2. Author\n");
    printf("  3. Genre\n");
    printf("  4. Publication year range\n");
    printf("  5. Availability (1 or 0)\n");
    printf("Choice: ");
    scanf("%d", &criterion);

    char query[100];
    int min_year = 0, max_year = 0, avail = 1;

    if (criterion >= 1 && criterion <= 3) {
        printf("Enter search text: ");
        scanf(" %99[^\n]", query);
    } else if (criterion == 4) {
        printf("Min year: ");
        scanf("%d", &min_year);
        printf("Max year: ");
        scanf("%d", &max_year);
    } else {
        printf("Status (1 = Available, 0 = Borrowed): ");
        scanf("%d", &avail);
    }

    int found = 0;
    for (int i = 0; i < count; i++) {
        int match = 0;
        if (criterion == 1 && strstr(books[i].title, query) != NULL) match = 1;
        if (criterion == 2 && strstr(books[i].author, query) != NULL) match = 1;
        if (criterion == 3 && strstr(books[i].genre, query) != NULL) match = 1;
        if (criterion == 4 && books[i].year >= min_year && books[i].year <= max_year) match = 1;
        if (criterion == 5 && books[i].available == avail) match = 1;

        if (match) {
            if (found == 0) {
                print_header();
            }
            print_book(books[i], i);
            found++;
        }
    }

    if (found == 0) {
        printf("\nNo matching books found.\n");
    } else {
        printf("Found %d book(s).\n", found);
    }
}

int main(void) {
    Book *books = NULL;
    int count = 0;
    int next_id = 1;
    int choice;

    do {
        printf("\n=== LIBRARY MENU ===\n");
        printf("1. Read books from keyboard\n");
        printf("2. Load books from file\n");
        printf("3. Display all books\n");
        printf("4. Save books to file\n");
        printf("5. Add a book\n");
        printf("6. Modify a book\n");
        printf("7. Delete a book\n");
        printf("8. Sort books\n");
        printf("9. Filter books\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: books = read_from_keyboard(books, &count, &next_id); break;
            case 2: books = load_from_file(books, &count, &next_id); break;
            case 3: display_books(books, count); break;
            case 4: save_to_file(books, count); break;
            case 5: books = add_one_book(books, &count, &next_id); break;
            case 6: modify_book(books, count); break;
            case 7: books = delete_book(books, &count); break;
            case 8: sort_books(books, count); break;
            case 9: filter_books(books, count); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid option.\n"); break;
        }
    } while (choice != 0);

    free(books);
    return 0;
}
