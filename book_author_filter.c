#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct BookDetail {
    char title[50];
    char author[35];
    char genre[20];
    int year;
    float rating;
};

void displayBook(struct BookDetail book) {
    printf("\nTitle: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Genre: %s\n", book.genre);
    printf("Year: %d\n", book.year);
    printf("Rating: %.1f\n", book.rating);
}

int main(void) {
    struct BookDetail books[MAX_BOOKS], temp;
    int n, choice, i, j;
    char search[35];
    float minRating;
    int minYear, maxYear;

    printf("Enter number of books (1-%d): ", MAX_BOOKS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_BOOKS) {
        printf("Invalid number of books.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\nEnter details for book %d:\n", i + 1);

        printf("Title: ");
        scanf(" %49[^\n]", books[i].title);

        printf("Author: ");
        scanf(" %34[^\n]", books[i].author);

        printf("Genre: ");
        scanf(" %19[^\n]", books[i].genre);

        printf("Publication year (1000-2026): ");
        if (scanf("%d", &books[i].year) != 1 ||
            books[i].year < 1000 || books[i].year > 2026) {
            printf("Invalid publication year.\n");
            return 1;
        }

        printf("Rating (0-5): ");
        if (scanf("%f", &books[i].rating) != 1 ||
            books[i].rating < 0.0f || books[i].rating > 5.0f) {
            printf("Invalid rating. Enter a value from 0 to 5.\n");
            return 1;
        }
    }

    printf("\n--- Book Filter Menu ---\n");
    printf("1. Search by author\n");
    printf("2. Filter by minimum rating\n");
    printf("3. Filter by publication year range\n");
    printf("4. Sort by rating (highest to lowest)\n");
    printf("5. Sort by publication year (newest to oldest)\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice.\n");
        return 1;
    }

    switch (choice) {
        case 1: {
            int found = 0;
            printf("Enter author name: ");
            scanf(" %34[^\n]", search);

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].author, search) == 0) {
                    displayBook(books[i]);
                    found = 1;
                }
            }
            if (!found) {
                printf("No books found for that author.\n");
            }
            break;
        }

        case 2: {
            int found = 0;
            printf("Enter minimum rating (0-5): ");
            if (scanf("%f", &minRating) != 1 ||
                minRating < 0.0f || minRating > 5.0f) {
                printf("Invalid minimum rating.\n");
                return 1;
            }

            for (i = 0; i < n; i++) {
                if (books[i].rating >= minRating) {
                    displayBook(books[i]);
                    found = 1;
                }
            }
            if (!found) {
                printf("No books match that rating.\n");
            }
            break;
        }

        case 3: {
            int found = 0;
            printf("Enter minimum and maximum publication year: ");
            if (scanf("%d %d", &minYear, &maxYear) != 2 ||
                minYear < 1000 || maxYear > 2026 || minYear > maxYear) {
                printf("Invalid year range.\n");
                return 1;
            }

            for (i = 0; i < n; i++) {
                if (books[i].year >= minYear &&
                    books[i].year <= maxYear) {
                    displayBook(books[i]);
                    found = 1;
                }
            }
            if (!found) {
                printf("No books found in that year range.\n");
            }
            break;
        }

        case 4:
        case 5:
            for (i = 0; i < n - 1; i++) {
                for (j = i + 1; j < n; j++) {
                    int shouldSwap = 0;

                    if (choice == 4 &&
                        books[i].rating < books[j].rating) {
                        shouldSwap = 1;
                    } else if (choice == 5 &&
                               books[i].year < books[j].year) {
                        shouldSwap = 1;
                    }

                    if (shouldSwap) {
                        temp = books[i];
                        books[i] = books[j];
                        books[j] = temp;
                    }
                }
            }

            printf("\nSorted book list:\n");
            for (i = 0; i < n; i++) {
                displayBook(books[i]);
            }
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}
