
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

const int TABLE_SIZE = 101;
const int STACK_SIZE = 1000;

struct Car
{
    int id;
    string brand;
    string model;
    int year;
    double price;
};

struct Node
{
    Car data;
    Node* next;

    Node(Car c)
    {
        data = c;
        next = nullptr;
    }
};

class LinkedList
{
private:
    Node* head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    ~LinkedList()
    {
        Node* temp;

        while (head != nullptr)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool isEmpty()
    {
        return head == nullptr;
    }

    bool insert(Car c)
    {
        if (search(c.id) != nullptr)
            return false;

        Node* newNode = new Node(c);

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;

            while (temp->next != nullptr)
                temp = temp->next;

            temp->next = newNode;
        }

        return true;
    }

    Node* search(int id)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.id == id)
                return temp;

            temp = temp->next;
        }

        return nullptr;
    }

    bool remove(int id)
    {
        if (head == nullptr)
            return false;

        if (head->data.id == id)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        Node* temp = head;

        while (temp->next != nullptr)
        {
            if (temp->next->data.id == id)
            {
                Node* del = temp->next;
                temp->next = del->next;
                delete del;
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    void print()
    {
        if (head == nullptr)
        {
            cout << "The showroom is empty." << endl;
            return;
        }

        Node* temp = head;

        cout << endl;
        cout << "========== SHOWROOM CARS ==========" << endl;

        while (temp != nullptr)
        {
            cout << "ID: " << temp->data.id << endl;
            cout << "Brand: " << temp->data.brand << endl;
            cout << "Model: " << temp->data.model << endl;
            cout << "Year: " << temp->data.year << endl;
            cout << "Price: " << temp->data.price << endl;
            cout << "-----------------------------------" << endl;

            temp = temp->next;
        }
    }

    void printToFile(ofstream &file)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            file << temp->data.id << "|"
                 << temp->data.brand << "|"
                 << temp->data.model << "|"
                 << temp->data.year << "|"
                 << temp->data.price << endl;

            temp = temp->next;
        }
    }
};

struct HashNode
{
    Car data;
    HashNode* next;

    HashNode(Car c)
    {
        data = c;
        next = nullptr;
    }
};

class HashTable
{
private:
    HashNode* table[TABLE_SIZE];

    int hashFunction(int id)
    {
        return id % TABLE_SIZE;
    }

public:
    HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = nullptr;
    }

    ~HashTable()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            HashNode* temp = table[i];

            while (temp != nullptr)
            {
                HashNode* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }

    void insert(Car c)
    {
        int index = hashFunction(c.id);

        HashNode* temp = table[index];

        while (temp != nullptr)
        {
            if (temp->data.id == c.id)
            {
                temp->data = c;
                return;
            }

            temp = temp->next;
        }

        HashNode* newNode = new HashNode(c);
        newNode->next = table[index];
        table[index] = newNode;
    }

    Car* search(int id)
    {
        int index = hashFunction(id);

        HashNode* temp = table[index];

        while (temp != nullptr)
        {
            if (temp->data.id == id)
                return &temp->data;

            temp = temp->next;
        }

        return nullptr;
    }

    bool remove(int id)
    {
        int index = hashFunction(id);

        HashNode* temp = table[index];
        HashNode* previous = nullptr;

        while (temp != nullptr)
        {
            if (temp->data.id == id)
            {
                if (previous == nullptr)
                    table[index] = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                return true;
            }

            previous = temp;
            temp = temp->next;
        }

        return false;
    }
};

class Stack
{
private:
    Car sales[STACK_SIZE];
    int top;

public:
    Stack()
    {
        top = -1;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    bool isFull()
    {
        return top == STACK_SIZE - 1;
    }

    bool push(Car c)
    {
        if (isFull())
            return false;

        top++;
        sales[top] = c;

        return true;
    }

    bool pop(Car &c)
    {
        if (isEmpty())
            return false;

        c = sales[top];
        top--;

        return true;
    }

    void load(Car c)
    {
        push(c);
    }

    void save(ofstream &file)
    {
        for (int i = 0; i <= top; i++)
        {
            file << sales[i].id << "|"
                 << sales[i].brand << "|"
                 << sales[i].model << "|"
                 << sales[i].year << "|"
                 << sales[i].price << endl;
        }
    }
};

class Dealership
{
private:
    LinkedList showroom;
    HashTable cars;
    Stack sales;

    void printCar(Car c)
    {
        cout << endl;
        cout << "Car ID: " << c.id << endl;
        cout << "Brand: " << c.brand << endl;
        cout << "Model: " << c.model << endl;
        cout << "Year: " << c.year << endl;
        cout << "Price: " << c.price << endl;
    }

    void saveFiles()
    {
        ofstream carFile("cars.txt");
        ofstream salesFile("sales.txt");

        if (carFile.is_open())
        {
            showroom.printToFile(carFile);
            carFile.close();
        }
        else
        {
            cout << "Could not save cars file." << endl;
        }

        if (salesFile.is_open())
        {
            sales.save(salesFile);
            salesFile.close();
        }
        else
        {
            cout << "Could not save sales file." << endl;
        }
    }

public:
    Dealership()
    {
        loadFiles();
    }

    void loadFiles()
    {
        ifstream carFile("cars.txt");
        string line;

        if (carFile.is_open())
        {
            while (getline(carFile, line))
            {
                stringstream ss(line);
                string id, brand, model, year, price;

                getline(ss, id, '|');
                getline(ss, brand, '|');
                getline(ss, model, '|');
                getline(ss, year, '|');
                getline(ss, price, '|');

                if (id.empty() || brand.empty() || model.empty()
                    || year.empty() || price.empty())
                    continue;

                try
                {
                    Car c;

                    c.id = stoi(id);
                    c.brand = brand;
                    c.model = model;
                    c.year = stoi(year);
                    c.price = stod(price);

                    if (showroom.insert(c))
                        cars.insert(c);
                }
                catch (...)
                {
                    continue;
                }
            }

            carFile.close();
        }

        ifstream salesFile("sales.txt");

        if (salesFile.is_open())
        {
            while (getline(salesFile, line))
            {
                stringstream ss(line);
                string id, brand, model, year, price;

                getline(ss, id, '|');
                getline(ss, brand, '|');
                getline(ss, model, '|');
                getline(ss, year, '|');
                getline(ss, price, '|');

                if (id.empty() || brand.empty() || model.empty()
                    || year.empty() || price.empty())
                    continue;

                try
                {
                    Car c;

                    c.id = stoi(id);
                    c.brand = brand;
                    c.model = model;
                    c.year = stoi(year);
                    c.price = stod(price);

                    sales.load(c);
                }
                catch (...)
                {
                    continue;
                }
            }

            salesFile.close();
        }
    }

    void addCar()
    {
        Car c;

        cout << "Enter car ID: ";
        cin >> c.id;

        if (c.id < 0 || cars.search(c.id) != nullptr)
        {
            cout << "Invalid or existing ID." << endl;
            return;
        }

        cin.ignore();

        cout << "Enter brand: ";
        getline(cin, c.brand);

        cout << "Enter model: ";
        getline(cin, c.model);

        cout << "Enter year: ";
        cin >> c.year;

        cout << "Enter price: ";
        cin >> c.price;

        if (c.brand.empty() || c.model.empty()
            || c.year <= 0 || c.price < 0)
        {
            cout << "Invalid car information." << endl;
            return;
        }

        showroom.insert(c);
        cars.insert(c);

        saveFiles();

        cout << "Car added successfully." << endl;
    }

    void editCar()
    {
        int id;

        cout << "Enter the ID of the car to edit: ";
        cin >> id;

        Node* temp = showroom.search(id);

        if (temp == nullptr)
        {
            cout << "Car not found." << endl;
            return;
        }

        Car c = temp->data;

        cin.ignore();

        cout << "Enter new brand: ";
        getline(cin, c.brand);

        cout << "Enter new model: ";
        getline(cin, c.model);

        cout << "Enter new year: ";
        cin >> c.year;

        cout << "Enter new price: ";
        cin >> c.price;

        if (c.brand.empty() || c.model.empty()
            || c.year <= 0 || c.price < 0)
        {
            cout << "Invalid car information." << endl;
            return;
        }

        temp->data = c;
        cars.insert(c);

        saveFiles();

        cout << "Car updated successfully." << endl;
    }

    void deleteCar()
    {
        int id;

        cout << "Enter car ID to delete: ";
        cin >> id;

        if (showroom.remove(id))
        {
            cars.remove(id);
            saveFiles();

            cout << "Car deleted successfully." << endl;
        }
        else
        {
            cout << "Car not found." << endl;
        }
    }

    void printCars()
    {
        showroom.print();
    }

    void searchCar()
    {
        int id;

        cout << "Enter car ID to search: ";
        cin >> id;

        Car* c = cars.search(id);

        if (c == nullptr)
        {
            cout << "Car not found." << endl;
            return;
        }

        printCar(*c);
    }

    void sellCar()
    {
        int id;

        cout << "Enter the ID of the car to sell: ";
        cin >> id;

        Node* temp = showroom.search(id);

        if (temp == nullptr)
        {
            cout << "Car not found." << endl;
            return;
        }

        if (sales.isFull())
        {
            cout << "Sales history stack is full." << endl;
            return;
        }

        Car c = temp->data;

        sales.push(c);
        showroom.remove(id);
        cars.remove(id);

        saveFiles();

        cout << "Car sold successfully." << endl;
    }

    void undoSale()
    {
        if (sales.isEmpty())
        {
            cout << "There are no sales to undo." << endl;
            return;
        }

        Car c;

        sales.pop(c);

        if (cars.search(c.id) != nullptr)
        {
            cout << "Cannot undo: another car has the same ID." << endl;
            sales.push(c);
            return;
        }

        showroom.insert(c);
        cars.insert(c);

        saveFiles();

        cout << "Last sale has been undone." << endl;
        cout << "Restored car ID: " << c.id << endl;
    }

    void exitProgram()
    {
        saveFiles();

        cout << "Data saved successfully." << endl;
        cout << "Thank you for using the dealership system." << endl;
    }
};

int main()
{
    Dealership dealership;

    int choice;

    do
    {
        cout << endl;
        cout << "========== CAR DEALERSHIP ==========" << endl;
        cout << "1. Add a car" << endl;
        cout << "2. Edit a car" << endl;
        cout << "3. Delete a car" << endl;
        cout << "4. Print all cars" << endl;
        cout << "5. Search for a car" << endl;
        cout << "6. Sell a car" << endl;
        cout << "7. Undo last sale" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            dealership.addCar();
            break;

        case 2:
            dealership.editCar();
            break;

        case 3:
            dealership.deleteCar();
            break;

        case 4:
            dealership.printCars();
            break;

        case 5:
            dealership.searchCar();
            break;

        case 6:
            dealership.sellCar();
            break;

        case 7:
            dealership.undoSale();
            break;

        case 8:
            dealership.exitProgram();
            break;

        default:
            cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 8);

    return 0;
}
