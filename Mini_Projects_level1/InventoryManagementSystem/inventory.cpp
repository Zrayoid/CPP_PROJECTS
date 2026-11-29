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
            select <= 0 || select >= 9)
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

    for (int i = *size; i < *capacity; i++)
    {
        expandArray(Products, capacity, size);

        id = getValidId();
        name = getValidName();
        price = getValidPrice();
        quantity = getValidQuantity();

        inventory p(id, name, price, quantity);
        Products[i] = p;

        cout << endl;

        (*size)++;
    }
}

// Search product
int findProduct(inventory *product, int size)
{
    int index;
    for (int i = 0; i < size; i++)
    {
        if (index == product[i].getId())
        {
            return i;
        }
    }
    return -1;
}

void retrieveProduct(inventory *product, int size)
{
    int index = findProduct(product, size);

    if (index != -1)
    {
        product[index].getDetails();
    }
}

// Display all products
void showProducts(inventory *pro, int aSize)
{
    for (int i = 0; i < aSize; i++)
    {
        pro[i].getDetails();
    }
}

// ============================================================
// 05. FILE OPERATIONS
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
            product[*size].setId(stoi(id));
            product[*size].setName(name);
            product[*size].setPrice(stof(price));
            product[*size].setQuantity(stoi(quantity));

            (*size)++;

            expandArray(product, capacity, size);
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
             << " 5. Stock Management \n"
             << " 6. Inventory Summary \n"
             << " 7. Display All Products \n"
             << " 8. Exit " << endl;

        choice = getValidOperations();

        switch (choice)
        {
        case 1:
            // Add products
            noteProducts(product, capacity, size);
            break;

        case 2:
            // Update Product Details
            break;

        case 3:
            // Search Products
            retrieveProduct(product, *capacity);
            break;

        case 4:
            // Delete Products
            break;

        case 5:
            // Stock Management
            break;

        case 6:
            // Inventory Summary
            break;

        case 7:
            // Display Products
            break;

        case 8:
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
