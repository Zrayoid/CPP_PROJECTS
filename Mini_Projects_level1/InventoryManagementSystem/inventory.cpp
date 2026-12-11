#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include <cctype>
#include <fstream>
#include <cmath>

using namespace std;

// ============================================================
// 01. CLASS DEFINITION
// ============================================================

class inventory
{
private:
    int id;
    string name;
    float price;
    int quantity;

public:
    // Default Constructor
    inventory()
    {
        id = 0;
        name = "";
        price = 0;
        quantity = 0;
    }

    // Parameterized Constructor
    inventory(int id, string name, float price, int quantity)
        : id(id), name(name), price(price), quantity(quantity) {}

    // Setters
    void setId(int id)
    {
        this->id = id;
    }

    void setName(string name)
    {
        this->name = name;
    }

    void setPrice(float price)
    {
        this->price = price;
    }

    void setQuantity(int quantity)
    {
        this->quantity = quantity;
    }

    // Getters
    int getId()
    {
        return id;
    }

    string getName()
    {
        return name;
    }

    float getPrice()
    {
        return price;
    }

    int getQuantity()
    {
        return quantity;
    }

    // Display Product Details
    void getDetails()
    {
        cout << " ID: " << id << "\n"
             << " Product: " << name << "\n"
             << " Price: " << price << "\n"
             << " quantity: " << quantity << "\n";
    }
};

// ============================================================
// 02. INPUT VALIDATION
// ============================================================
int getUniqueId(inventory *product, int size);

// Validate operation selection
int getValidOperations()
{
    int select;
    string input;

    while (true)
    {
        cout << " Select the operation: ";
        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> select) ||
            (ss >> ws, ss.peek() != EOF) ||
            select <= 0 || select >= 8)
        {
            cout << " Invalid input! Try again. ";
        }
        else
        {
            return select;
        }
    }
}

int getValidId()
{
    int id;
    string input;

    while (true)
    {
        cout << " Enter id: ";
        getline(cin, input);
        stringstream ss(input);

        if (!(ss >> id) || (ss >> ws, ss.peek() != EOF) || id <= 0)
        {
            cout << " Invalid id! Try Again\n ";
        }
        else
        {
            break;
        }
    }
    return id;
}

float getValidPrice()
{
    float price;
    string input;

    while (true)
    {
        cout << " Enter price: ";
        getline(cin, input);
        stringstream ss(input);

        if (!(ss >> price) || (ss >> ws, ss.peek() != EOF) || price <= 0 || !isfinite(price))
        {
            cout << " Invalid price!! \n Try Again!!";
        }
        else
        {
            break;
        }
    }
    return price;
}

string getValidName()
{
    string name;
    bool correctName;
    while (true)
    {
        correctName = true;
        cout << " Enter Product Name: ";
        getline(cin, name);

        if (name.empty())
        {
            correctName = false;
        }

        if (name.find_first_not_of(' ') == string::npos)
        {
            correctName = false;
        }

        for (char ch : name)
        {
            unsigned char uch = static_cast<unsigned char>(ch);
            if (!isalpha(uch) && ch != ' ' && ch != '-' && ch != '\'')
            {
                correctName = false;
                break;
            }
        }

        if (correctName)
        {
            return name;
        }

        cout << " Invalid name!! \n Try again.\n";
    }
}

int getValidQuantity()
{
    string input;
    int quantity;

    while (true)
    {
        cout << " Enter quantity: ";
        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> quantity) || (ss >> ws, ss.peek() != EOF) || quantity <= 0)
        {
            cout << " Invalid Quantity!! \n Try again! ";
        }
        else
        {
            break;
        }
    }
    return quantity;
}

// ============================================================
// 03. MEMORY MANAGEMENT
// ============================================================

void expandArray(inventory *&products, int *capacity, int *size)
{
    if (*capacity == *size)
    {
        inventory *newProducts = new inventory[(*capacity) * 2];

        for (int i = 0; i < *size; i++)
        {
            newProducts[i] = products[i];
        }
        delete[] products;
        products = newProducts;

        *capacity *= 2;
    }
}

// ============================================================
// 04. PRODUCT MANAGEMENT
// ============================================================

// Add products to array
void noteProducts(inventory *&Products, int *capacity, int *size)
{
    int id;
    string name;
    float price;
    int quantity;
    int count = 0;
    int tempId;
    while (true)
    {
        string input;
        cout << " Enter number of products: ";
        getline(cin, input);
        stringstream ss(input);

        if (!(ss >> count) || (ss >> ws, ss.peek() != EOF) || count < 1)
        {
            cout << " Invalid input! Try again\n";
        }
        else
        {
            break;
        }
    }
    for (int i = 0; i < count; i++)
    {
        expandArray(Products, capacity, size);
        id = getUniqueId(Products, *size);
        name = getValidName();
        price = getValidPrice();
        quantity = getValidQuantity();

        inventory p(id, name, price, quantity);
        Products[*size] = p;

        cout << endl;

        (*size)++;
    }
}

// Search product
int findProduct(inventory *product, int size, int id)
{
    int index = id;
    for (int i = 0; i < size; i++)
    {
        if (index == product[i].getId())
        {
            return i;
        }
    }
    return -1;
}

void showSearchedProduct(inventory *product, int size, int id)
{
    int index = findProduct(product, size, id);

    if (index != -1)
    {
        cout << " Product id: " << product[index].getId() << endl
             << " Product Name: " << product[index].getName() << endl
             << " Product Price: " << product[index].getPrice() << endl
             << " Product Quantity: " << product[index].getQuantity() << endl;
    }
    else
    {
        cout << " Product Not found!!" << endl;
    }
}

// Update Product details
void updateProduct(inventory *product, int size)
{
    int index;
    int id, quantity;
    float price;
    int select = 0;
    string input;
    while (select != 3)
    {
        cout << "\n=============Update Menu============\n";
        cout << " 1. Update Price \n"
             << " 2. Update Quantity \n"
             << " 3. Exit \n";

        while (true)
        {
            cout << " Select the operation: ";
            getline(cin, input);

            stringstream ss(input);

            if (!(ss >> select) ||
                (ss >> ws, ss.peek() != EOF) ||
                select <= 0 || select >= 4)
            {
                cout << " Invalid input! Try again. ";
            }
            else
            {
                break;
            }
        }

        switch (select)
        {
        case 1:
        {
            id = getValidId();
            index = findProduct(product, size, id);
            if (index != -1)
            {
                cout << " Current Price: " << product[index].getPrice();

                cout << " \n Enter new price\n ";
                price = getValidPrice();
                product[index].setPrice(price);
                // saveData(product, size);
            }
            else
            {
                cout << " Product doesn't exists\n";
            }

            break;
        }
        case 2:
        {
            id = getValidId();
            index = findProduct(product, size, id);
            if (index != -1)
            {
                cout << " Current Quantity: " << product[index].getQuantity();

                cout << " \nEnter new quantity \n ";
                quantity = getValidQuantity();
                product[index].setQuantity(quantity);
                // saveData(product, size);
            }
            else
            {
                cout << " Product doesn't exists\n";
            }

            break;
        }
        case 3:

            break;
        }
    }
}

// Display all products
void showProducts(inventory *pro, int aSize)
{
    for (int i = 0; i < aSize; i++)
    {
        cout << endl;
        pro[i].getDetails();
    }
}

// ============================================================
//                      DELETE PRODUCTS
// ============================================================

void deleteProducts(inventory *product, int *size)
{
    int id = getValidId();
    int index = findProduct(product, *size, id);

    if (index != -1)
    {
        for (int i = index; i < *size - 1; i++)
        {
            product[i] = product[i + 1];
        }
        (*size)--;
        cout << " Product Deleted!!!\n";
    }
    else
    {
        cout << " Product not found!!";
    }
}

// LOW stocks checker
void checkLowStock(inventory *product, int size)
{
    for (int i = 0; i < size; i++)
    {
        if (product[i].getQuantity() < 6)
        {
            cout << " stock is low for product id: " << product[i].getId() << endl;
        }
    }
}

// inventory summary

void inventorySummary(inventory *product, int size)
{
    int totalProducts = size;
    int totalUnits = 0;
    int lowStock = 0;
    int outOfStock = 0;

    double totalValue = 0;

    for (int i = 0; i < size; i++)
    {
        int quantity = product[i].getQuantity();

        totalUnits += quantity;
        totalValue += product[i].getPrice() * quantity;

        if (quantity == 0)
        {
            outOfStock++;
        }
        else if (quantity < 5)
        {
            lowStock++;
        }
    }

    cout << "\n========== INVENTORY SUMMARY ==========\n";

    cout << " Total Product Types : " << totalProducts << endl;
    cout << " Total Units         : " << totalUnits << endl;
    cout << " Total Inventory Value: " << totalValue << endl;
    cout << " Low Stock Products  : " << lowStock << endl;
    cout << " Out of Stock        : " << outOfStock << endl;

    cout << "=======================================\n";
}

// ============================================================
//                      05. FILE OPERATIONS
// ============================================================

// Count existing records in file

// Load records from file into array
void loadData(inventory *&product, int *capacity, int *size)
{
    ifstream file;
    file.open("Inventory.txt");

    string line;

    if (!file.is_open())
    {
        cout << " File not found!\n";
        return;
    }

    *size = 0;

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, name, price, quantity;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, price, ',');
        getline(ss, quantity, ',');

        try
        {
            expandArray(product, capacity, size);

            product[*size].setId(stoi(id));
            product[*size].setName(name);
            product[*size].setPrice(stof(price));
            product[*size].setQuantity(stoi(quantity));

            (*size)++;
        }
        catch (const exception &e)
        {
            cout << " Invalid record skipped: " << e.what() << '\n';
        }
    }

    file.close();

    cout << " Data Loaded!\n";
}

// Save records from array into file
void saveData(inventory *product, int Size)
{
    ofstream file;
    file.open("Inventory.txt");

    if (!file.is_open())
    {
        cout << " Unable to Open file!\n";
        return;
    }

    for (int i = 0; i < Size; i++)
    {
        file << product[i].getId() << ","
             << product[i].getName() << ","
             << product[i].getPrice() << ","
             << product[i].getQuantity() << "\n";
    }

    file.close();

    cout << " Data Saved!\n";
}

//=============================================================
// Dublicate checker
// ============================================================
int getUniqueId(inventory *product, int size)
{
    int index;
    int id;
    while (true)
    {
        id = getValidId();
        index = findProduct(product, size, id);

        if (index != -1)
        {
            cout << " Id already Exists ! try again " << endl;
        }
        else
        {
            break;
        }
    }
    return id;
}

// ============================================================
// 06. OPERATION CENTER
// ============================================================

void operationCenter(inventory *&product, int *capacity, int *size)
{
    int choice = 0;

    while (true)
    {
        cout << "\n------------------------Operation Menu------------------------\n"
             << " 1. Add Products \n"
             << " 2. Update Product Details \n"
             << " 3. Search Products \n"
             << " 4. Delete Product \n"
             << " 5. Inventory Summary \n"
             << " 6. Display All Products \n"
             << " 7. Exit " << endl;

        choice = getValidOperations();
        checkLowStock(product, *size);
        switch (choice)
        {
        case 1:
            // Add products
            noteProducts(product, capacity, size);
            break;

        case 2:
            // Update Product Details
            updateProduct(product, *size);
            break;

        case 3:
        {
            // Search Products
            int id = getValidId();
            showSearchedProduct(product, *size, id);
            break;
        }
        case 4:
            // Delete Products
            deleteProducts(product, size);
            break;
        case 5:
            // Inventory Summary
            inventorySummary(product, *size);
            break;

        case 6:
            // Display Products
            showProducts(product, *size);
            break;

        case 7:
            // Exit
            return;

        default:
            cout << " Invalid Input! ";
            break;
        }
    }
}

// ============================================================
// 07. MAIN FUNCTION
// ============================================================

int main()
{
    int size = 0;
    int capacity = 5;
    // Calculate capacity

    // Allocate dynamic array
    inventory *products = new inventory[capacity];

    // Load existing records
    loadData(products, &capacity, &size);

    // Start operation center
    operationCenter(products, &capacity, &size);

    // Save records
    saveData(products, size);

    // Release memory
    delete[] products;

    return 0;
}
