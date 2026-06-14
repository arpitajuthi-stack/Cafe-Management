#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to represent a menu item
struct MenuItem {
    int id;
    char name[50];
    float price;
    char category[30];
    int quantity;
};

// Structure to represent an order
struct Order {
    int orderId;
    char customerName[50];
    char date[20];
    float totalAmount;
    int items[10]; // Array of menu item IDs
    int quantities[10]; // Corresponding quantities
    int itemCount;
};

// Structure to represent an employee
struct Employee {
    int id;
    char name[50];
    char position[30];
    float salary;
    char phone[15];
};

// Function prototypes
void adminLogin();
void employeeLogin();
void adminMenu();
void employeeMenu();
void addMenuItem();
void viewMenu();
void updateMenuItem();
void deleteMenuItem();
void placeOrder();
void viewOrders();
void addEmployee();
void viewEmployees();
void updateEmployee();
void deleteEmployee();
void generateReport();
void readDataFromFiles();
void writeDataToFiles();
void redirect();

// Global arrays
struct MenuItem menu[100];
struct Order orders[100];
struct Employee employees[50];

// Counters
int totalMenuItems = 0;
int totalOrders = 0;
int totalEmployees = 0;

char title[] = "Cafe Management System\n=======================\n";

int main() {
    // Load data from files
    readDataFromFiles();

    int choice;

    printf("%s\n", title);
    printf("Welcome to Cafe Management System\n\n");

    printf("1. Login as Admin\n");
    printf("2. Login as Employee\n");
    printf("3. Exit\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);
    printf("\n");

    switch(choice) {
        case 1:
            adminLogin();
            break;
        case 2:
            employeeLogin();
            break;
        case 3:
            printf("Exiting program...\nThank you for using Cafe Management System.\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
            main();
    }

    return 0;
}

void adminLogin() {
    char username[50];
    char password[50];

    printf("%s\n", title);
    printf("Admin Login\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    // Default admin credentials
    if(strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("Login successful!\n");
        adminMenu();
    } else {
        printf("Login failed. Invalid credentials.\n");
        redirect();
    }
}

void employeeLogin() {
    int id;
    char name[50];

    printf("%s\n", title);
    printf("Employee Login\n");
    printf("Enter your ID: ");
    scanf("%d", &id);
    printf("Enter your name: ");
    scanf("%s", name);

    int found = 0;
    for(int i = 0; i < totalEmployees; i++) {
        if(employees[i].id == id && strcmp(employees[i].name, name) == 0) {
            found = 1;
            printf("Login successful!\n");
            employeeMenu();
            break;
        }
    }

    if(!found) {
        printf("Login failed. Employee not found.\n");
        redirect();
    }
}

void adminMenu() {
    int choice;

    while(1) {
        printf("%s\n", title);
        printf("Admin Menu\n");
        printf("1. Add Menu Item\n");
        printf("2. View Menu\n");
        printf("3. Update Menu Item\n");
        printf("4. Delete Menu Item\n");
        printf("5. View Orders\n");
        printf("6. Add Employee\n");
        printf("7. View Employees\n");
        printf("8. Update Employee\n");
        printf("9. Delete Employee\n");
        printf("10. Generate Report\n");
        printf("11. Logout\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch(choice) {
            case 1:
                addMenuItem();
                break;
            case 2:
                viewMenu();
                break;
            case 3:
                updateMenuItem();
                break;
            case 4:
                deleteMenuItem();
                break;
            case 5:
                viewOrders();
                break;
            case 6:
                addEmployee();
                break;
            case 7:
                viewEmployees();
                break;
            case 8:
                updateEmployee();
                break;
            case 9:
                deleteEmployee();
                break;
            case 10:
                generateReport();
                break;
            case 11:
                printf("Logging out...\n");
                redirect();
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void employeeMenu() {
    int choice;

    while(1) {
        printf("%s\n", title);
        printf("Employee Menu\n");
        printf("1. View Menu\n");
        printf("2. Place Order\n");
        printf("3. View Orders\n");
        printf("4. Logout\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch(choice) {
            case 1:
                viewMenu();
                break;
            case 2:
                placeOrder();
                break;
            case 3:
                viewOrders();
                break;
            case 4:
                printf("Logging out...\n");
                redirect();
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

void addMenuItem() {
    if(totalMenuItems < 100) {
        printf("%s\n", title);
        printf("Add New Menu Item\n");

        menu[totalMenuItems].id = totalMenuItems + 1;

        printf("Enter item name: ");
        scanf(" %[^\n]", menu[totalMenuItems].name);

        printf("Enter price: ");
        scanf("%f", &menu[totalMenuItems].price);

        printf("Enter category: ");
        scanf(" %[^\n]", menu[totalMenuItems].category);

        printf("Enter initial quantity: ");
        scanf("%d", &menu[totalMenuItems].quantity);

        totalMenuItems++;
        writeDataToFiles();

        printf("Menu item added successfully!\n");
    } else {
        printf("Maximum menu items reached. Cannot add more.\n");
    }
}

void viewMenu() {
    printf("%s\n", title);
    printf("Menu Items\n");
    printf("ID\tName\t\tPrice\tCategory\tQuantity\n");
    printf("------------------------------------------------------------\n");

    for(int i = 0; i < totalMenuItems; i++) {
        printf("%d\t%s\t\t%.2f\t%s\t%d\n",
               menu[i].id,
               menu[i].name,
               menu[i].price,
               menu[i].category,
               menu[i].quantity);
    }

    if(totalMenuItems == 0) {
        printf("No menu items found.\n");
    }
}

void updateMenuItem() {
    int id;
    printf("%s\n", title);
    printf("Update Menu Item\n");
    printf("Enter menu item ID to update: ");
    scanf("%d", &id);

    int found = -1;
    for(int i = 0; i < totalMenuItems; i++) {
        if(menu[i].id == id) {
            found = i;
            break;
        }
    }

    if(found != -1) {
        printf("Enter new name (current: %s): ", menu[found].name);
        scanf(" %[^\n]", menu[found].name);

        printf("Enter new price (current: %.2f): ", menu[found].price);
        scanf("%f", &menu[found].price);

        printf("Enter new category (current: %s): ", menu[found].category);
        scanf(" %[^\n]", menu[found].category);

        printf("Enter new quantity (current: %d): ", menu[found].quantity);
        scanf("%d", &menu[found].quantity);

        writeDataToFiles();
        printf("Menu item updated successfully!\n");
    } else {
        printf("Menu item not found.\n");
    }
}

void deleteMenuItem() {
    int id;
    printf("%s\n", title);
    printf("Delete Menu Item\n");
    printf("Enter menu item ID to delete: ");
    scanf("%d", &id);

    int found = -1;
    for(int i = 0; i < totalMenuItems; i++) {
        if(menu[i].id == id) {
            found = i;
            break;
        }
    }

    if(found != -1) {
        for(int i = found; i < totalMenuItems - 1; i++) {
            menu[i] = menu[i + 1];
        }
        totalMenuItems--;
        writeDataToFiles();
        printf("Menu item deleted successfully!\n");
    } else {
        printf("Menu item not found.\n");
    }
}

void placeOrder() {
    if(totalMenuItems == 0) {
        printf("No menu items available. Please add items first.\n");
        return;
    }

    printf("%s\n", title);
    printf("Place New Order\n");

    orders[totalOrders].orderId = totalOrders + 1;

    printf("Enter customer name: ");
    scanf(" %[^\n]", orders[totalOrders].customerName);

    // Get current date
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(orders[totalOrders].date, "%02d-%02d-%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

    orders[totalOrders].itemCount = 0;
    orders[totalOrders].totalAmount = 0;

    int moreItems = 1;
    while(moreItems && orders[totalOrders].itemCount < 10) {
        viewMenu();
        int itemId, quantity;

        printf("Enter menu item ID: ");
        scanf("%d", &itemId);

        printf("Enter quantity: ");
        scanf("%d", &quantity);

        int found = -1;
        for(int i = 0; i < totalMenuItems; i++) {
            if(menu[i].id == itemId) {
                found = i;
                break;
            }
        }

        if(found != -1) {
            if(menu[found].quantity >= quantity) {
                orders[totalOrders].items[orders[totalOrders].itemCount] = itemId;
                orders[totalOrders].quantities[orders[totalOrders].itemCount] = quantity;
                orders[totalOrders].totalAmount += menu[found].price * quantity;
                orders[totalOrders].itemCount++;

                // Update stock
                menu[found].quantity -= quantity;

                printf("Item added to order.\n");
            } else {
                printf("Insufficient quantity available. Only %d left.\n", menu[found].quantity);
            }
        } else {
            printf("Menu item not found.\n");
        }

        printf("Add more items? (1 for Yes, 0 for No): ");
        scanf("%d", &moreItems);
    }

    printf("Order placed successfully! Total amount: $%.2f\n", orders[totalOrders].totalAmount);
    totalOrders++;
    writeDataToFiles();
}

void viewOrders() {
    printf("%s\n", title);
    printf("All Orders\n");

    if(totalOrders == 0) {
        printf("No orders found.\n");
        return;
    }

    for(int i = 0; i < totalOrders; i++) {
        printf("Order ID: %d\n", orders[i].orderId);
        printf("Customer: %s\n", orders[i].customerName);
        printf("Date: %s\n", orders[i].date);
        printf("Items:\n");

        for(int j = 0; j < orders[i].itemCount; j++) {
            for(int k = 0; k < totalMenuItems; k++) {
                if(menu[k].id == orders[i].items[j]) {
                    printf("  - %s (x%d) - $%.2f\n",
                           menu[k].name,
                           orders[i].quantities[j],
                           menu[k].price * orders[i].quantities[j]);
                    break;
                }
            }
        }

        printf("Total Amount: $%.2f\n", orders[i].totalAmount);
        printf("----------------------------------------\n");
    }
}

void addEmployee() {
    if(totalEmployees < 50) {
        printf("%s\n", title);
        printf("Add New Employee\n");

        employees[totalEmployees].id = totalEmployees + 1;

        printf("Enter employee name: ");
        scanf(" %[^\n]", employees[totalEmployees].name);

        printf("Enter position: ");
        scanf(" %[^\n]", employees[totalEmployees].position);

        printf("Enter salary: ");
        scanf("%f", &employees[totalEmployees].salary);

        printf("Enter phone number: ");
        scanf("%s", employees[totalEmployees].phone);

        totalEmployees++;
        writeDataToFiles();

        printf("Employee added successfully!\n");
    } else {
        printf("Maximum employees reached. Cannot add more.\n");
    }
}

void viewEmployees() {
    printf("%s\n", title);
    printf("Employees\n");
    printf("ID\tName\t\tPosition\tSalary\tPhone\n");
    printf("------------------------------------------------------------\n");

    for(int i = 0; i < totalEmployees; i++) {
        printf("%d\t%s\t\t%s\t%.2f\t%s\n",
               employees[i].id,
               employees[i].name,
               employees[i].position,
               employees[i].salary,
               employees[i].phone);
    }

    if(totalEmployees == 0) {
        printf("No employees found.\n");
    }
}

void updateEmployee() {
    int id;
    printf("%s\n", title);
    printf("Update Employee\n");
    printf("Enter employee ID to update: ");
    scanf("%d", &id);

    int found = -1;
    for(int i = 0; i < totalEmployees; i++) {
        if(employees[i].id == id) {
            found = i;
            break;
        }
    }

    if(found != -1) {
        printf("Enter new name (current: %s): ", employees[found].name);
        scanf(" %[^\n]", employees[found].name);

        printf("Enter new position (current: %s): ", employees[found].position);
        scanf(" %[^\n]", employees[found].position);

        printf("Enter new salary (current: %.2f): ", employees[found].salary);
        scanf("%f", &employees[found].salary);

        printf("Enter new phone (current: %s): ", employees[found].phone);
        scanf("%s", employees[found].phone);

        writeDataToFiles();
        printf("Employee updated successfully!\n");
    } else {
        printf("Employee not found.\n");
    }
}

void deleteEmployee() {
    int id;
    printf("%s\n", title);
    printf("Delete Employee\n");
    printf("Enter employee ID to delete: ");
    scanf("%d", &id);

    int found = -1;
    for(int i = 0; i < totalEmployees; i++) {
        if(employees[i].id == id) {
            found = i;
            break;
        }
    }

    if(found != -1) {
        for(int i = found; i < totalEmployees - 1; i++) {
            employees[i] = employees[i + 1];
        }
        totalEmployees--;
        writeDataToFiles();
        printf("Employee deleted successfully!\n");
    } else {
        printf("Employee not found.\n");
    }
}

void generateReport() {
    printf("%s\n", title);
    printf("Sales Report\n");
    printf("========================================\n");

    if(totalOrders == 0) {
        printf("No sales data available.\n");
        return;
    }

    float totalRevenue = 0;
    for(int i = 0; i < totalOrders; i++) {
        totalRevenue += orders[i].totalAmount;
    }

    printf("Total Orders: %d\n", totalOrders);
    printf("Total Revenue: $%.2f\n", totalRevenue);

    // Most popular items
    printf("\nMost Popular Items:\n");

    // Create an array to track item sales
    int itemSales[100] = {0}; // Assuming max 100 menu items

    for(int i = 0; i < totalOrders; i++) {
        for(int j = 0; j < orders[i].itemCount; j++) {
            int itemId = orders[i].items[j];
            itemSales[itemId - 1] += orders[i].quantities[j]; // itemId starts from 1
        }
    }

    // Find top 5 items
    for(int i = 0; i < 5 && i < totalMenuItems; i++) {
        int maxIndex = 0;
        for(int j = 1; j < totalMenuItems; j++) {
            if(itemSales[j] > itemSales[maxIndex]) {
                maxIndex = j;
            }
        }

        if(itemSales[maxIndex] > 0) {
            printf("%d. %s - %d sold\n", i+1, menu[maxIndex].name, itemSales[maxIndex]);
            itemSales[maxIndex] = -1; // Mark as processed
        }
    }
}

void readDataFromFiles() {
    FILE *file;

    // Read menu items
    file = fopen("menu.txt", "r");
    if(file != NULL) {
        while(fscanf(file, "%d,%[^,],%f,%[^,],%d\n",
                    &menu[totalMenuItems].id,
                    menu[totalMenuItems].name,
                    &menu[totalMenuItems].price,
                    menu[totalMenuItems].category,
                    &menu[totalMenuItems].quantity) != EOF) {
            totalMenuItems++;
        }
        fclose(file);
    }

    // Read orders
    file = fopen("orders.txt", "r");
    if(file != NULL) {
        while(fscanf(file, "%d,%[^,],%[^,],%f,%d,",
                    &orders[totalOrders].orderId,
                    orders[totalOrders].customerName,
                    orders[totalOrders].date,
                    &orders[totalOrders].totalAmount,
                    &orders[totalOrders].itemCount) != EOF) {
            for(int i = 0; i < orders[totalOrders].itemCount; i++) {
                fscanf(file, "%d,%d,",
                       &orders[totalOrders].items[i],
                       &orders[totalOrders].quantities[i]);
            }
            fscanf(file, "\n");
            totalOrders++;
        }
        fclose(file);
    }

    // Read employees
    file = fopen("employees.txt", "r");
    if(file != NULL) {
        while(fscanf(file, "%d,%[^,],%[^,],%f,%s\n",
                    &employees[totalEmployees].id,
                    employees[totalEmployees].name,
                    employees[totalEmployees].position,
                    &employees[totalEmployees].salary,
                    employees[totalEmployees].phone) != EOF) {
            totalEmployees++;
        }
        fclose(file);
    }
}

void writeDataToFiles() {
    FILE *file;

    // Write menu items
    file = fopen("menu.txt", "w");
    if(file != NULL) {
        for(int i = 0; i < totalMenuItems; i++) {
            fprintf(file, "%d,%s,%.2f,%s,%d\n",
                    menu[i].id,
                    menu[i].name,
                    menu[i].price,
                    menu[i].category,
                    menu[i].quantity);
        }
        fclose(file);
    }

    // Write orders
    file = fopen("orders.txt", "w");
    if(file != NULL) {
        for(int i = 0; i < totalOrders; i++) {
            fprintf(file, "%d,%s,%s,%.2f,%d,",
                    orders[i].orderId,
                    orders[i].customerName,
                    orders[i].date,
                    orders[i].totalAmount,
                    orders[i].itemCount);

            for(int j = 0; j < orders[i].itemCount; j++) {
                fprintf(file, "%d,%d,",
                        orders[i].items[j],
                        orders[i].quantities[j]);
            }
            fprintf(file, "\n");
        }
        fclose(file);
    }

    // Write employees
    file = fopen("employees.txt", "w");
    if(file != NULL) {
        for(int i = 0; i < totalEmployees; i++) {
            fprintf(file, "%d,%s,%s,%.2f,%s\n",
                    employees[i].id,
                    employees[i].name,
                    employees[i].position,
                    employees[i].salary,
                    employees[i].phone);
        }
        fclose(file);
    }
}

void redirect() {
    printf("\n");
    main();
}
