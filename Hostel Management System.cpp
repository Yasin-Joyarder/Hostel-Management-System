#include <iostream>
#include <fstream>

using namespace std;

const int MAX_HOSTELS = 10;

// R 1: Hostel Class
class Hostel {
private:
    string name;
    int rent;
    int totalBeds;
    int availableBeds;

public:
    Hostel() {
        name = "";
        rent = 0;
        totalBeds = 0;
        availableBeds = 0;
    }

    Hostel(string n, int r, int b) {
        this->name = n;
        this->rent = r;
        this->totalBeds = b;
        this->availableBeds = b;
    }

    Hostel(string n, int r, int total, int avail) {
        this->name = n;
        this->rent = r;
        this->totalBeds = total;
        this->availableBeds = avail;
    }

    string getName() { return name; }
    int getRent() { return rent; }
    int getTotalBeds() { return totalBeds; }
    int getAvailableBeds() { return availableBeds; }
    int getBookedBeds() { return totalBeds - availableBeds; }

// R 5: Operator Overloading
    int operator > (const Hostel& other) {
        return (this->rent > other.rent) ? 1 : 0;
    }

    bool reserveBed() {
        if (availableBeds > 0) {
            availableBeds--;
            return true;
        }
        return false;
    }
};

//R 1: Base Class
class Person {
protected:
    string name;
    string id;
public:
    Person(string n, string i) {
        this->name = n;
        this->id = i;
    }
    virtual ~Person() {}
    virtual void menu(Hostel hostels[], int& count) = 0; // Pure Virtual
};

// R 3: Student Class
class Student : public Person {
private:
    string address;
public:
    Student(string n, string i, string a) : Person(n, i) {
        this->address = a;
    }

    void menu(Hostel hostels[], int& count) {
        bool active = true;
        while (active) {
            system("cls");
            cout << "\n\t--- STUDENT PANEL ---" << endl;
            cout << "\tWelcome: " << name << endl;
            cout << "\t1. View Status\n\t2. Book a Bed\n\t3. Comparison (OOP)\n\t4. Logout\n\tChoice: ";
            int choice;
            if (!(cin >> choice)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
            cin.ignore();

// Switch Case in Student Menu
            switch (choice) {
                case 1:
                    cout << "\n\tName\tRent\tAvailable Seats" << endl;
                    for (int i = 0; i < count; i++) {
                        cout << "\t" << hostels[i].getName() << "\t" << hostels[i].getRent()
                             << "\t" << hostels[i].getAvailableBeds() << endl;
                    }
                    system("pause");
                    break;

                case 2: {
//  Show bed status automatically at the time of booking
                    cout << "\n\t--- AVAILABLE HOSTELS ---" << endl;
                    cout << "\tName\tRent\tAvailable Seats" << endl;
                    for (int i = 0; i < count; i++) {
                        cout << "\t" << hostels[i].getName() << "\t" << hostels[i].getRent()
                             << "\t" << hostels[i].getAvailableBeds() << endl;
                    }
                    cout << "\t--------------------------" << endl;

                    string hName;
                    cout << "\tEnter Room Name: "; getline(cin, hName);
                    bool found = false;
                    for (int i = 0; i < count; i++) {
                        if (hostels[i].getName() == hName) {
                            found = true;
                            if (hostels[i].reserveBed()) {
                                ofstream outFile("Bookings.txt", ios::app);
                                outFile << id << "|" << name << "|" << hName << endl;
                                outFile.close();
                                cout << "\t[SUCCESS] Booked!";
                            } else cout << "\t[ERROR] Full!";
                            break;
                        }
                    }
                    if (!found) cout << "\t[ERROR] Not found.";
                    cin.get();
                    break;
                }

                case 3:
                    if (count >= 2) {
                        if ((hostels[0] > hostels[1]) == 1)
                            cout << "\t" << hostels[0].getName() << " is expensive." << endl;
                        else cout << "\t" << hostels[1].getName() << " is expensive/equal." << endl;
                    } else cout << "\tNeed 2 hostels." << endl;
                    system("pause");
                    break;

                case 4:
                    active = false;
                    break;
            }
        }
    }
};

//R 3: Admin Class
class Admin : public Person {
public:
    Admin(string n, string i) : Person(n, i) {}

    void menu(Hostel hostels[], int& count) {
        bool active = true;
        while (active) {
            system("cls");
            cout << "\n\t--- ADMIN PANEL ---" << endl;
            cout << "\t1. Add Room\n\t2. Occupancy Report\n\t3. View Bookings\n\t4. Save & Logout\n\tChoice: ";
            int choice; cin >> choice;
            cin.ignore();

// Switch Case in Admin Menu
            switch (choice) {
                case 1:
                    if (count < MAX_HOSTELS) {
                        string hn; int hr, hb;
                        cout << "\tRoom Name: "; getline(cin, hn);
                        cout << "\tMonthly Rent: "; cin >> hr;
                        if (hr < 0) cout << "\t[ERROR] Negative Rent!";
                        else {
                            cout << "\tBed Capacity: "; cin >> hb;
                            hostels[count] = Hostel(hn, hr, hb);
                            count++;
                            cout << "\t[SUCCESS] Added.";
                        }
                    }
                    cin.ignore(); cin.get();
                    break;

                case 2:
                    system("cls");
                    cout << "\n\t--- OCCUPANCY REPORT ---" << endl;
                    cout << "\tName\tRent\tBooked\tAvailable" << endl;
                    for (int i = 0; i < count; i++) {
                        cout << "\t" << hostels[i].getName() << "\t" << hostels[i].getRent()
                             << "\t" << hostels[i].getBookedBeds() << "\t" << hostels[i].getAvailableBeds() << endl;
                    }
                    system("pause");
                    break;

                case 3:
                    system("cls");
                    {
                        ifstream inFile("Bookings.txt");
                        string line;
                        if (!inFile) cout << "\tNo records." << endl;
                        else { while (getline(inFile, line)) cout << "\t" << line << endl; inFile.close(); }
                    }
                    system("pause");
                    break;

                case 4: {
                    ofstream outFile("HostelData.txt");
                    for (int i = 0; i < count; i++) {
                        outFile << hostels[i].getName() << endl << hostels[i].getRent() << " "
                                << hostels[i].getTotalBeds() << " " << hostels[i].getAvailableBeds() << endl;
                    }
                    outFile.close();
                    active = false;
                    break;
                }
            }
        }
    }
};

//File Management
void loadHostels(Hostel hostels[], int& count) {
    ifstream inFile("HostelData.txt");
    if (!inFile) return;
    string n; int r, t, a;
    while (getline(inFile, n) && inFile >> r >> t >> a) {
        inFile.ignore();
        hostels[count] = Hostel(n, r, t, a);
        count++;
    }
    inFile.close();
}

int main() {
    Hostel hostelArray[MAX_HOSTELS];
    int hostelCount = 0;
    loadHostels(hostelArray, hostelCount);

    while (true) {
        system("cls");
        cout << "\n\t================================" << endl;
        cout << "\t    HOSTEL MANAGEMENT SYSTEM" << endl;
        cout << "\t================================" << endl;
        cout << "\t1. Admin Login\n\t2. Student Login\n\t3. Exit\n\tChoice: ";
        int mChoice;
        if (!(cin >> mChoice)) { cin.clear(); cin.ignore(1000, '\n'); continue; }
        cin.ignore();

// Switch Case in Main Menu
        switch (mChoice) {
            case 1: {
                string pw; cout << "\tPassword: "; cin >> pw;
                if (pw == "admin123") {
                    Admin admin("SystemManager", "ADM-01");
                    admin.menu(hostelArray, hostelCount);
                } else { cout << "\t[ERROR] Denied."; cin.ignore(); cin.get(); }
                break;
            }
            case 2: {
                string n, r, a;
                cout << "\tFull Name: "; getline(cin, n);
                cout << "\tStudent ID: "; getline(cin, r);
                cout << "\tAddress: "; getline(cin, a);
                Student student(n, r, a);
                student.menu(hostelArray, hostelCount);
                break;
            }
            case 3:
                return 0;

            default:
                cout << "\tInvalid Choice!";
                cin.get();
        }
    }
}
