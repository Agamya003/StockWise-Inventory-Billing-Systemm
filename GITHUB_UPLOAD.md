# GitHub upload guide

## Suggested repository details

**Repository name:** `StockWise-Inventory-Billing-System`

**Description:** A beginner-friendly C console application for product management, inventory tracking, billing, and low-stock alerts, with file-based product storage.

**Visibility:** Public (recommended for a portfolio project)

**Suggested topics:**

`c` `c-programming` `inventory-management` `billing-system` `file-handling` `console-application` `beginner-project`

## Upload using Git

1. Extract `StockWise-GitHub-Ready.zip`.
2. Open the extracted `StockWise-GitHub` folder in VS Code.
3. On GitHub, create a new repository named `StockWise-Inventory-Billing-System`.
4. Choose Public if you want recruiters and other developers to see it.
5. Do not select the options to add a README, `.gitignore`, or license: those files are already in this project.
6. Copy the repository's HTTPS URL.
7. Open the VS Code terminal in the project folder and run these commands, replacing `YOUR-USERNAME` with your GitHub username:

```bash
git init
git add .
git commit -m "Initial commit: StockWise inventory and billing system"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/StockWise-Inventory-Billing-System.git
git push -u origin main
```

If Git asks you to identify yourself, configure your commit name and email:

```bash
git config --global user.name "Your Name"
git config --global user.email "you@example.com"
```

Use the email associated with your GitHub account if you want commits connected to your profile. Never put passwords or access tokens in source files.

## Before publishing

- Replace the author name and example profile URL in `README.md`.
- Compile the program and make sure it runs on your computer.
- Optionally take a screenshot of the running menu and add it to a `screenshots` folder, then link it from the README.
- Check that `products.txt` is not staged. It is ignored by `.gitignore`; `products.example.txt` is included as safe sample data.
- Review the README's limitations and make sure you understand what the program does and does not do.

## Later updates

After changing the code, use:

```bash
git add .
git commit -m "Describe your change"
git push
```
