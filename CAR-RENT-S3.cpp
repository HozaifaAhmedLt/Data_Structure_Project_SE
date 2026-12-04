#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

string trimString(string s) {
    int start = 0;
    while (start < s.length() && s[start] == ' ') start++;
    int end = s.length() - 1;
    while (end >= start && s[end] == ' ') end--;
    if (end < start) return "";
    return s.substr(start, end - start + 1);
}

class Car {
public:
    string car_no;
    string car_id;
    double rent_per_day;
    string company;
    string model;
    string type;
    bool isAvailable;
};

class Customer {
public:
    string car_no;
    string cnic;
    string phone_no;
    string name;
};

class CarNode {
public:
    Car data;
    CarNode* next;
    CarNode(Car c) {
        data = c;
        next = NULL;
    }
};

class CarList {
public:
    CarNode* head;
    CarList() {
        head = NULL;
    }

    void addToList(Car c) {
        CarNode* n = new CarNode(c);
        n->next = head;
        head = n;
    }

    bool deleteAtPosition(int pos) {
        if (head == NULL || pos < 1) return false;
        if (pos == 1) {
            CarNode* del = head;
            head = head->next;
            delete del;
            return true;
        }
        CarNode* temp = head;
        int i = 1;
        while (temp != NULL && i < pos - 1) {
            temp = temp->next;
            i++;
        }
        if (temp == NULL || temp->next == NULL) return false;
        CarNode* del = temp->next;
        temp->next = del->next;
        delete del;
        return true;
    }

    CarNode* findByNode(int pos) {
        if (pos < 1) return NULL;
        CarNode* temp = head;
        int i = 1;
        while (temp != NULL) {
            if (i == pos) return temp;
            temp = temp->next;
            i++;
        }
        return NULL;
    }

    void showCarsByType(string wantedType) {
        cout << "\n===== CARS OF TYPE: " << wantedType << " =====\n";
        CarNode* temp = head;
        bool found = false;
        int pos = 1;
        while (temp != NULL) {
            if (temp->data.type == wantedType) {
                cout << "=========================\n";
                cout << "Node No: " << pos << endl;
                cout << "CAR no (Plate): " << temp->data.car_no << endl;
                cout << "Company: " << temp->data.company << endl;
                cout << "Model: " << temp->data.model << endl;
                cout << "Car ID: " << temp->data.car_id << endl;
                cout << "Type: " << temp->data.type << endl;
                cout << "Rent: " << temp->data.rent_per_day << endl;
                if (temp->data.isAvailable) cout << "Status: Available" << endl;
                else cout << "Status: On Rent" << endl;
                found = true;
            }
            temp = temp->next;
            pos++;
        }
        if (!found) cout << "No cars found of this type!\n";
    }

    void showAllCars() {
        cout << "\n===== ALL CARS =====\n";
        if (head == NULL) {
            cout << "No cars found!\n";
            return;
        }
        CarNode* temp = head;
        int pos = 1;
        while (temp != NULL) {
            cout << "=========================\n";
            cout << "Node No: " << pos << endl;
            cout << "CAR no (Plate): " << temp->data.car_no << endl;
            cout << "Company: " << temp->data.company << endl;
            cout << "Model: " << temp->data.model << endl;
            cout << "Car ID: " << temp->data.car_id << endl;
            cout << "Type: " << temp->data.type << endl;
            cout << "Rent: " << temp->data.rent_per_day << endl;
            if (temp->data.isAvailable) cout << "Status: Available" << endl;
            else cout << "Status: On Rent" << endl;
            temp = temp->next;
            pos++;
        }
    }

    void loadCarsFromFile() {
        ifstream CAR("car.txt");
        if (!CAR) return;
        string line;
        while (getline(CAR, line)) {
            if (line == "") continue;
            stringstream ss(line);
            Car c;
            getline(ss, c.car_no, ',');
            getline(ss, c.company, ',');
            getline(ss, c.car_id, ',');
            string rentStr;
            getline(ss, rentStr, ',');
            getline(ss, c.type, ',');
            getline(ss, c.model, ',');
            string availStr;
            getline(ss, availStr);
            if (rentStr == "") continue;
            c.car_no = trimString(c.car_no);
            c.company = trimString(c.company);
            c.car_id = trimString(c.car_id);
            c.type = trimString(c.type);
            c.model = trimString(c.model);
            c.rent_per_day = stod(trimString(rentStr));
            availStr = trimString(availStr);
            if (availStr == "") {
                c.isAvailable = true;
            } else if (availStr == "0" || availStr == "On Rent") {
                c.isAvailable = false;
            } else {
                c.isAvailable = true;
            }
            CarNode* n = new CarNode(c);
            if (head == NULL) {
                head = n;
            } else {
                CarNode* temp = head;
                while (temp->next != NULL) temp = temp->next;
                temp->next = n;
            }
        }
        CAR.close();
    }

    void saveCarsToFile() {
        ofstream CAR("car.txt");
        CarNode* temp = head;
        while (temp != NULL) {
            int avail = 1;
            if (temp->data.isAvailable == false) avail = 0;
            CAR << temp->data.car_no << "," << temp->data.company << "," << temp->data.car_id << "," << temp->data.rent_per_day << "," << temp->data.type << "," << temp->data.model << "," << avail << endl;
            temp = temp->next;
        }
        CAR.close();
    }
};

CarList carList;

double getDouble(string msg) {
    double x;
    while (true) {
        cout << msg;
        cin >> x;
        if (cin.fail()) {
            cout << "Invalid! Enter numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

int getInt(string msg) {
    int x;
    while (true) {
        cout << msg;
        cin >> x;
        if (cin.fail()) {
            cout << "Invalid! Enter numbers only.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            cin.ignore(1000, '\n');
            return x;
        }
    }
}

string getTypeFromChoice(int t) {
    if (t == 1) return "SUV";
    if (t == 2) return "Sedan";
    if (t == 3) return "Hatchback";
    return "Sedan";
}

int main() {
    carList.loadCarsFromFile();

    while (true) {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1 - Admin\n";
        cout << "2 - Customer\n";
        cout << "3 - Exit\n";
        int choice = getInt("Enter your choice: ");

        if (choice == 3) {
            cout << "Exit successfully\n";
            break;
        }

        if (choice == 1) {
            while (true) {
                cout << "\n===== ADMIN MENU =====\n";
                cout << "1 - Add a Car\n";
                cout << "2 - Delete Car\n";
                cout << "3 - See all Cars\n";
                cout << "4 - View Customer Details\n";
                cout << "0 - Back to Main Menu\n";
                int a = getInt("Enter choice: ");
                if (a == 0) break;

                if (a == 1) {
                    Car c;
                    cout << "\n===== ADD CAR =====\n";
                    cout << "Car no (Number Plate e.g LEA-123): ";
                    getline(cin, c.car_no);
                    c.car_no = trimString(c.car_no);
                    cout << "Car Company / Name (e.g Toyota): ";
                    getline(cin, c.company);
                    c.company = trimString(c.company);
                    cout << "Car Model (e.g Corolla Grande, Civic Oriel, Fortuner): ";
                    getline(cin, c.model);
                    c.model = trimString(c.model);
                    cout << "Car ID (Special ID e.g CAR-2024-XYZ): ";
                    getline(cin, c.car_id);
                    c.car_id = trimString(c.car_id);
                    cout << "Car Type:\n";
                    cout << "1 - SUV\n";
                    cout << "2 - Sedan\n";
                    cout << "3 - Hatchback\n";
                    int t = getInt("Enter Type (1-3): ");
                    c.type = getTypeFromChoice(t);
                    c.rent_per_day = getDouble("Rent per day: ");
                    c.isAvailable = true;
                    carList.addToList(c);
                    carList.saveCarsToFile();
                    cout << "Car added successfully!\n";
                }
                else if (a == 2) {
                    carList.showAllCars();
                    if (carList.head == NULL) continue;
                    int pos = getInt("Enter Node Number you want to delete: ");
                    CarNode* toDelete = carList.findByNode(pos);
                    if (toDelete == NULL) {
                        cout << "Invalid Node No!\n";
                    } else if (toDelete->data.isAvailable == false) {
                        cout << "Cannot delete! This car is On Rent.\n";
                    } else {
                        bool ok = carList.deleteAtPosition(pos);
                        if (ok) {
                            carList.saveCarsToFile();
                            cout << "Car at Node No " << pos << " deleted successfully!\n";
                        } else {
                            cout << "Invalid Node No!\n";
                        }
                    }
                }
                else if (a == 3) {
                    carList.showAllCars();
                }
                else if (a == 4) {
                    ifstream CUSTOMER("customer.txt");
                    if (!CUSTOMER) {
                        cout << "No customer records found.\n";
                    } else {
                        string line;
                        cout << "\n===== CUSTOMER DETAILS =====\n";
                        while (getline(CUSTOMER, line))
                            cout << line << endl;
                        CUSTOMER.close();
                    }
                }
                else {
                    cout << "Invalid choice!\n";
                }
            }
        }

        else if (choice == 2) {
            while (true) {
                cout << "\n===== CUSTOMER MENU =====\n";
                cout << "1 - See all Cars & Rent\n";
                cout << "2 - Return Car\n";
                cout << "0 - Back to Main Menu\n";
                int c = getInt("Enter choice: ");
                if (c == 0) break;

                if (c == 1) {
                    cout << "\nWhich type of car do you want to see?\n";
                    cout << "1 - SUV\n";
                    cout << "2 - Sedan\n";
                    cout << "3 - Hatchback\n";
                    cout << "4 - Show All\n";
                    int t = getInt("Enter Type (1-4): ");
                    if (t < 1 || t > 4) {
                        cout << "Invalid Type!\n";
                        continue;
                    }
                    if (t == 4) {
                        carList.showAllCars();
                    } else {
                        string wantedType = getTypeFromChoice(t);
                        carList.showCarsByType(wantedType);
                    }

                    int nodeNo = getInt("\nEnter Node No of the car you want to rent: ");

                    CarNode* selected = carList.findByNode(nodeNo);
                    if (selected == NULL) {
                        cout << "Node No not found! Please enter the Node No shown above.\n";
                        continue;
                    }

                    if (selected->data.isAvailable == false) {
                        cout << "Sorry! This car is already On Rent. Please select another car.\n";
                        continue;
                    }

                    cout << "\nYou selected: " << selected->data.company << " " << selected->data.model
                         << " | Plate: " << selected->data.car_no
                         << " | Rent: " << selected->data.rent_per_day << endl;

                    Customer cs;
                    cs.car_no = selected->data.car_no;
                    cout << "\n===== YOUR DETAILS =====\n";
                    cout << "Your Name: ";
                    getline(cin, cs.name);
                    cout << "CNIC (e.g 35202-1234567-1): ";
                    getline(cin, cs.cnic);
                    cout << "Phone No (e.g 0300-1234567): ";
                    getline(cin, cs.phone_no);

                    double days = getDouble("How many days do you want it for? Days: ");
                    double total = selected->data.rent_per_day * days;

                    cout << "\n===== BILL =====\n";
                    cout << "Car: " << selected->data.company << " " << selected->data.model << " (" << selected->data.car_no << ")\n";
                    cout << "Car ID: " << selected->data.car_id << endl;
                    cout << "Node No: " << nodeNo << endl;
                    cout << "Rent per day: " << selected->data.rent_per_day << " PKR\n";
                    cout << "Days: " << days << endl;
                    cout << "Total Amount: " << total << " PKR\n";
                    cout << "Thank you, " << cs.name << "!\n";

                    selected->data.isAvailable = false;
                    carList.saveCarsToFile();

                    ofstream CUSTOMER("customer.txt", ios::app);
                    CUSTOMER << "=========================\n";
                    CUSTOMER << "Car no: " << cs.car_no
                             << "\nCar: " << selected->data.company << " " << selected->data.model
                             << "\nCar ID: " << selected->data.car_id
                             << "\nNode No: " << nodeNo
                             << "\nCustomer Name: " << cs.name
                             << "\nCNIC: " << cs.cnic
                             << "\nPhone No: " << cs.phone_no
                             << "\nDays: " << days
                             << "\nTotal Bill: " << total << " PKR" << endl;
                    CUSTOMER.close();
                }
                else if (c == 2) {
                    cout << "\n===== RETURN CAR =====\n";
                    carList.showAllCars();
                    if (carList.head == NULL) continue;
                    int nodeNo = getInt("\nEnter Node No of the car you want to return: ");
                    CarNode* selected = carList.findByNode(nodeNo);
                    if (selected == NULL) {
                        cout << "Node No not found! Please enter the Node No shown above.\n";
                        continue;
                    }
                    if (selected->data.isAvailable == true) {
                        cout << "This car is already Available. It is not On Rent.\n";
                        continue;
                    }
                    selected->data.isAvailable = true;
                    carList.saveCarsToFile();
                    cout << "Car returned successfully!\n";
                    cout << "Car: " << selected->data.company << " " << selected->data.model
                         << " (" << selected->data.car_no << ") is now Available.\n";
                }
                else {
                    cout << "Invalid choice!\n";
                }
            }
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}
