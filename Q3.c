#include <stdio.h>
#include <stdlib.h>

struct Book {
    int id;
    char title[100];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n) {
    return malloc(n * sizeof(struct Book));   
}

void inputBooks(struct Book *books, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nBook %d\n", i + 1);
        printf("ID: ");
        scanf("%d", &books[i].id);
        printf("Title: ");
        scanf(" %[^\n]", books[i].title);   
        printf("Price (Rs): ");
        scanf("%f", &books[i].price);
        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n) {
    printf("\n%-6s %-25s %10s %5s\n", "ID", "Title", "Price", "Qty");
    for (int i = 0; i < n; i++)
        printf("%-6d %-25s %10.2f %5d\n", books[i].id, books[i].title, books[i].price, books[i].quantity);
}

float calculateTotalValue(struct Book *books, int n) {
    float total = 0;
    for (int i = 0; i < n; i++)
        total += books[i].price * books[i].quantity;
    return total;
}

int findMostExpensive(struct Book *books, int n) {
    int best = 0;
    for (int i = 1; i < n; i++)
        if (books[i].price > books[best].price)
            best = i;
    return best;
}

float calculateMedianPrice(struct Book *books, int n) {
    float *prices = malloc(n * sizeof(float));
    for (int i = 0; i < n; i++)
        prices[i] = books[i].price;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (prices[j] > prices[j + 1]) {
                float temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    float median;
    if (n % 2 == 1)
        median = prices[n / 2];
    else
        median = (prices[n / 2 - 1] + prices[n / 2]) / 2;

    free(prices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount) {
    float total = 0;
    *reorderCount = 0;

    for (int i = 0; i < n; i++) {
        if (books[i].quantity < 5) {
            int order = 10 - books[i].quantity;
            float cost = order * books[i].price * 0.8;
            printf("%s - order %d copies - Rs. %.2f\n", books[i].title, order, cost);
            total += cost;
            (*reorderCount)++;
        }
    }
    return total;
}

int main() {
    int n;

    printf("Number of books: ");
    scanf("%d", &n);
    while (n <= 0) {
        printf("Invalid! Enter a number greater than 0: ");
        scanf("%d", &n);
    }

    struct Book *books = allocateBooks(n);
    if (books == NULL) {
        printf("Memory could not be allocated.\n");
        return 1;
    }

    inputBooks(books, n);
    displayBooks(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", calculateTotalValue(books, n));

    int top = findMostExpensive(books, n);
    printf("Most expensive book: %s (Rs. %.2f)\n", books[top].title, books[top].price);
    printf("Median price: Rs. %.2f\n", calculateMedianPrice(books, n));

    printf("\nReorder report (stock below 5, restock to 10 copies):\n");
    int count;
    float reorderCost = calculateReorderCost(books, n, &count);
    if (count == 0) {
        printf("No books need to be reordered.\n");
    } else {
        printf("Books to reorder: %d\n", count);
        printf("Total reorder cost: Rs. %.2f\n", reorderCost);
    }

    free(books);
    return 0;
}
