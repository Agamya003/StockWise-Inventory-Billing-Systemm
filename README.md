# StockWise - Inventory and Billing Management System (C)

StockWise is a beginner-friendly, menu-driven inventory and billing management program written in **C**. It is designed as a console application for practising fundamental C programming concepts through a small retail-shop scenario.

## Features

- Add products with an automatically assigned product ID
- Display all products
- Search for a product by ID
- Update a product's price
- Restock an existing product
- Generate a customer bill with multiple product entries
- Deduct sold quantities from available stock
- Show low-stock alerts based on each product's reorder limit
- Display a basic sales report for the current program session
- Save and reload product information using a text file

## Concepts used

- Variables and data types
- Arrays and two-dimensional character arrays
- Functions and function declarations
- `if-else`, `switch`, `for`, and `while`
- Basic input validation
- File handling with `fopen`, `fscanf`, `fprintf`, and `fclose`

This version intentionally uses simple C arrays and functions. It does **not** use structures, pointers written by the learner, dynamic memory allocation, or a database.

## Requirements

- A C compiler, such as GCC
- Windows, Linux, or macOS

## Compile and run

### Windows (PowerShell with GCC)

Open the project folder in VS Code, then run:

```powershell
gcc -std=c99 -Wall -Wextra StockWise.c -o StockWise.exe
.\StockWise.exe
```

### Linux or macOS

```bash
gcc -std=c99 -Wall -Wextra StockWise.c -o stockwise
./stockwise
```

## How to use

1. Run the program.
2. Choose **1. Add Product** to add an item.
3. Choose **2. Display Products** to view the inventory.
4. Use the product ID for searching, changing prices, or restocking.
5. Choose **6. Generate Customer Bill** to sell one or more products. Enter `0` as the product ID when finished.
6. Choose **7. Low Stock Alert** to check products that need replenishment.
7. Choose **0. Exit** to close the program.

**Product-name limitation:** Product names must be a single word in this beginner version. For example, enter `USBMouse`, not `USB Mouse`.

## Data storage

The program creates `products.txt` in its working directory. It stores one product per line in this format:

```text
ID NAME PRICE STOCK LOW_STOCK_LIMIT
```

Product data is loaded when the application starts and saved after product or stock changes. Do not delete `products.txt` if you want to keep your saved inventory.

A sample file is provided as `products.example.txt`. To try the sample inventory, copy it to `products.txt` before running the program.

## Current limitations

This is an educational project, not production-ready retail software.

- Product names cannot contain spaces.
- The inventory is limited to 100 products.
- Prices and bill totals use `float`, which can produce rounding errors in financial calculations.
- The sales report counts bills and revenue only during the current run. Sales history is not saved between runs.
- The bill is displayed in the terminal; it is not exported as a separate invoice file.
- The program is intended for one user and does not include login or multi-user access.

## Possible future improvements

- Allow product names containing spaces
- Add a delete-product option
- Save sales history to a separate file
- Make sales reports persistent across program runs
- Use integer paise for accurate currency calculations
- Add discounts and tax calculations
- Add a graphical user interface
- Add automated tests

## Repository structure

```text
StockWise/
├── StockWise.c
├── README.md
├── products.example.txt
├── .gitignore
└── LICENSE
```

## Author

**Your Name**  
GitHub: [Your GitHub profile](https://github.com/your-username)

Replace the author name and profile link with your own details before publishing.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file.
