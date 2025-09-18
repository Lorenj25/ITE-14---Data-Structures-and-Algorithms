#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "products.txt"
#define MAX_NAME_LENGTH 100
#define INITIAL_CAPACITY 10

typedef struct {
    int barcode;
    char name[MAX_NAME_LENGTH];
    float price;
} Product;

Product *products = NULL;
int productCount = 0;
int capacity = INITIAL_CAPACITY;

void initializeProducts() {
    products = (Product *)malloc(capacity * sizeof(Product));
    if (!products) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
}

int generateBarcode() {
    return 1000 + productCount;
}

void addProduct() {
    if (productCount >= capacity) {
        capacity *= 2;
        products = (Product *)realloc(products, capacity * sizeof(Product));
        if (!products) {
            printf("Memory reallocation failed.\n");
            exit(1);
        }
    }

    printf("Enter product name: ");
    getchar();
    fgets(products[productCount].name, MAX_NAME_LENGTH, stdin);
    products[productCount].name[strcspn(products[productCount].name, "\n")] = 0;

    printf("Enter product price: ");
    scanf("%f", &products[productCount].price);

    products[productCount].barcode = generateBarcode();
    productCount++;

    printf("Product added successfully!\n");
}

void displayProducts() {
    if (productCount == 0) {
        printf("No products available.\n");
        return;
    }
    for (int i = 0; i < productCount; i++) {
        printf("Barcode: %d, Name: %s, Price: %.2f\n", products[i].barcode, products[i].name, products[i].price);
    }
}

void removeProduct() {
    int barcode;
    printf("Enter barcode of product to remove: ");
    scanf("%d", &barcode);

    for (int i = 0; i < productCount; i++) {
        if (products[i].barcode == barcode) {
            for (int j = i; j < productCount - 1; j++) {
                products[j] = products[j + 1];
            }
            productCount--;
            printf("Product removed successfully!\n");
            return;
        }
    }
    printf("Product not found!\n");
}

void saveToFile() {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        printf("Failed to open file for writing.\n");
        return;
    }

    for (int i = 0; i < productCount; i++) {
        fprintf(file, "%d,%s,%.2f\n", products[i].barcode, products[i].name, products[i].price);
    }
    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) return;

    while (fscanf(file, "%d,%99[^,],%f\n", &products[productCount].barcode, products[productCount].name, &products[productCount].price) == 3) {
        productCount++;
        if (productCount >= capacity) {
            capacity *= 2;
            products = (Product *)realloc(products, capacity * sizeof(Product));
            if (!products) {
                printf("Memory reallocation failed.\n");
                exit(1);
            }
        }
    }
    fclose(file);
}

void freeMemory() {
    free(products);
}

int main() {
    initializeProducts();
    loadFromFile();

    int choice;
    do {
        printf("\nRetail Product Management System\n");
        printf("1. Add Product\n2. Display Products\n3. Remove Product\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                saveToFile();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                removeProduct();
                saveToFile();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 4);

    freeMemory();
    return 0;
}
