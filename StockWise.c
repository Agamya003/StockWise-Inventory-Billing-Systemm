#include <stdio.h>

#define MAX 100

/* Global arrays used to store product information. */
int id[MAX];
char name[MAX][50];
float price[MAX];
int stock[MAX];
int limit[MAX];

int count = 0;
int nextID = 1;

/* These totals are for the current program session only. */
float totalRevenue = 0;
int totalBills = 0;

/* Function declarations */
int getInt(void);
float getFloat(void);
void loadProducts(void);
void saveProducts(void);
int searchID(int search);
void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void updatePrice(void);
void restockProduct(void);
void generateBill(void);
void lowStock(void);
void salesReport(void);

/* Read an integer and reject non-numeric input. */
int getInt(void) {
    int n;

    while (scanf("%d", &n) != 1) {
        int ch;
        printf("Invalid input! Enter a whole number: ");

        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the invalid input. */
        }

        if (ch == EOF) {
            return 0;
        }
    }

    return n;
}

/* Read a floating-point number and reject non-numeric input. */
float getFloat(void) {
    float n;

    while (scanf("%f", &n) != 1) {
        int ch;
        printf("Invalid input! Enter a number: ");

        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the invalid input. */
        }

        if (ch == EOF) {
            return 0.0f;
        }
    }

    return n;
}

/* Load saved product information when the program starts. */
void loadProducts(void) {
    FILE *fp = fopen("products.txt", "r");

    if (fp == NULL) {
        return; /* First run: the file does not exist yet. */
    }

    while (count < MAX &&
           fscanf(fp, "%d %49s %f %d %d",
                  &id[count],
                  name[count],
                  &price[count],
                  &stock[count],
                  &limit[count]) == 5) {

        if (id[count] > 0 && price[count] >= 0.0f &&
            stock[count] >= 0 && limit[count] >= 0) {

            if (id[count] >= nextID) {
                nextID = id[count] + 1;
            }

            count++;
        }
    }

    fclose(fp);
}

/* Save all products to a text file. */
void saveProducts(void) {
    FILE *fp = fopen("products.txt", "w");

    if (fp == NULL) {
        printf("Error: could not save product data!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %.2f %d %d\n",
                id[i], name[i], price[i], stock[i], limit[i]);
    }

    fclose(fp);
}

/* Return the array position of a product, or -1 if not found. */
int searchID(int search) {
    for (int i = 0; i < count; i++) {
        if (id[i] == search) {
            return i;
        }
    }

    return -1;
}

/* Add a new product. Product names must be one word in this version. */
void addProduct(void) {
    if (count >= MAX) {
        printf("Product storage is full!\n");
        return;
    }

    printf("\nEnter product name (one word): ");
    if (scanf("%49s", name[count]) != 1) {
        printf("Could not read product name.\n");
        return;
    }

    printf("Enter product price: ");
    do {
        price[count] = getFloat();
        if (price[count] <= 0.0f) {
            printf("Price must be positive. Try again: ");
        }
    } while (price[count] <= 0.0f);

    printf("Enter product quantity: ");
    do {
        stock[count] = getInt();
        if (stock[count] < 0) {
            printf("Quantity cannot be negative. Try again: ");
        }
    } while (stock[count] < 0);

    printf("Enter low stock limit: ");
    do {
        limit[count] = getInt();
        if (limit[count] < 0) {
            printf("Limit cannot be negative. Try again: ");
        }
    } while (limit[count] < 0);

    id[count] = nextID;

    printf("\nProduct added successfully!\n");
    printf("Product ID: %d\n", id[count]);

    count++;
    nextID++;
    saveProducts();
}

/* Display all saved products. */
void displayProducts(void) {
    if (count == 0) {
        printf("\nNo products available!\n");
        return;
    }

    printf("\n========== PRODUCT LIST ==========\n");
    printf("%-6s %-20s %-12s %-10s\n",
           "ID", "NAME", "PRICE", "STOCK");

    for (int i = 0; i < count; i++) {
        printf("%-6d %-20s Rs.%-9.2f %-10d\n",
               id[i], name[i], price[i], stock[i]);
    }
}

/* Search for a product by its ID. */
void searchProduct(void) {
    int search;

    printf("\nEnter product ID: ");
    search = getInt();

    int pos = searchID(search);

    if (pos == -1) {
        printf("Product not found!\n");
    } else {
        printf("\nProduct found!\n");
        printf("ID        : %d\n", id[pos]);
        printf("Name      : %s\n", name[pos]);
        printf("Price     : Rs.%.2f\n", price[pos]);
        printf("Stock     : %d\n", stock[pos]);
        printf("Low limit : %d\n", limit[pos]);
    }
}

/* Change the price of an existing product. */
void updatePrice(void) {
    int search;

    printf("\nEnter product ID: ");
    search = getInt();

    int pos = searchID(search);

    if (pos == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter new price: ");
    float newPrice;

    do {
        newPrice = getFloat();
        if (newPrice <= 0.0f) {
            printf("Price must be positive. Try again: ");
        }
    } while (newPrice <= 0.0f);

    price[pos] = newPrice;
    saveProducts();
    printf("Price updated successfully!\n");
}

/* Increase the stock quantity of an existing product. */
void restockProduct(void) {
    int search;

    printf("\nEnter product ID: ");
    search = getInt();

    int pos = searchID(search);

    if (pos == -1) {
        printf("Product not found!\n");
        return;
    }

    printf("Enter quantity to add: ");
    int quantity = getInt();

    if (quantity <= 0) {
        printf("Quantity must be positive!\n");
        return;
    }

    if (quantity > 2147483647 - stock[pos]) {
        printf("Stock limit exceeded!\n");
        return;
    }

    stock[pos] += quantity;
    saveProducts();

    printf("Stock updated successfully!\n");
    printf("Available stock: %d\n", stock[pos]);
}

/* Create a bill and deduct sold quantities from stock. */
void generateBill(void) {
    int search;
    int quantity;
    int items = 0;
    float total = 0.0f;

    printf("\n========== GENERATE BILL ==========\n");
    displayProducts();
    printf("\nEnter 0 as the product ID to finish billing.\n");

    while (1) {
        printf("\nEnter product ID: ");
        search = getInt();

        if (search == 0) {
            break;
        }

        int pos = searchID(search);

        if (pos == -1) {
            printf("Product not found!\n");
            continue;
        }

        printf("Enter quantity: ");
        quantity = getInt();

        if (quantity <= 0) {
            printf("Invalid quantity!\n");
            continue;
        }

        if (quantity > stock[pos]) {
            printf("Insufficient stock! Available stock: %d\n", stock[pos]);
            continue;
        }

        float amount = price[pos] * quantity;
        total += amount;
        stock[pos] -= quantity;
        items++;

        printf("Product : %s\n", name[pos]);
        printf("Quantity: %d\n", quantity);
        printf("Amount  : Rs.%.2f\n", amount);
    }

    if (items == 0) {
        printf("\nNo products purchased!\n");
        return;
    }

    printf("\n================================\n");
    printf("          CUSTOMER BILL         \n");
    printf("================================\n");
    printf("Total product entries: %d\n", items);
    printf("Total amount: Rs.%.2f\n", total);
    printf("================================\n");

    totalRevenue += total;
    totalBills++;
    saveProducts();

    printf("Thank you for shopping!\n");
}

/* Show products whose stock is at or below the low-stock limit. */
void lowStock(void) {
    int found = 0;

    printf("\n========== LOW STOCK ALERT ==========\n");

    for (int i = 0; i < count; i++) {
        if (stock[i] <= limit[i]) {
            printf("Product: %s | Stock: %d\n", name[i], stock[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("All products have sufficient stock!\n");
    }
}

/* Show sales totals for this run of the program. */
void salesReport(void) {
    printf("\n========== SALES REPORT ==========\n");
    printf("Total bills generated: %d\n", totalBills);
    printf("Total revenue: Rs.%.2f\n", totalRevenue);
    printf("Note: These sales totals reset when the program is restarted.\n");
}

/* Main menu. */
int main(void) {
    int choice;

    loadProducts();

    printf("\n====================================\n");
    printf("      STOCKWISE MANAGEMENT SYSTEM   \n");
    printf("====================================\n");

    while (1) {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product Price\n");
        printf("5. Restock Product\n");
        printf("6. Generate Customer Bill\n");
        printf("7. Low Stock Alert\n");
        printf("8. Sales Report\n");
        printf("0. Exit\n");
        printf("\nEnter your choice: ");

        choice = getInt();

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                displayProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updatePrice();
                break;
            case 5:
                restockProduct();
                break;
            case 6:
                generateBill();
                break;
            case 7:
                lowStock();
                break;
            case 8:
                salesReport();
                break;
            case 0:
                saveProducts();
                printf("\nThank you for using StockWise!\n");
                return 0;
            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }
}
