#include <iostream>
#include<fstream>
#include <iomanip>
using namespace std;
struct Payment{
    int pensionerid;
    int month;
    int year;
    double amount;
};
class Pensioner{
    private:
        int pensionerid;
        string name;
        int age;
        double monthlypen;
        bool isactive;
    public:
        void registerPensioner();
        void displayPensioner();
        void updatePension();
};
class PensionOffice{
    private:
        Payment payments[500];
        int paymentCount;
    public:
        void addPayment();
        void readPayment();
        void displayPayment();
        void statement(int id,int month,int year);
        void statement(int id,int startMonth,int startYear,int endMonth, int endYear);
    public:
        PensionOffice() {
            paymentCount = 0;
        }
};
void Pensioner::registerPensioner(){
    cout<<"Enter your pension id: "<<endl;
    cin>>pensionerid;
    cout<<"Enter your name: "<<endl;
    cin>>name;
    cout<<"Enter your age: "<<endl;
    cin>>age;
    cout<<"Enter your monthly pension: "<<endl;
    cin>>monthlypen;
    isactive=true;
}
void Pensioner::displayPensioner() {
    cout << "\n===== PENSIONER DETAILS =====\n";
    cout << "Pensioner ID: " << pensionerid << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Monthly Pension: Rs. " << monthlypen << endl;
    if (isactive) {
        cout << "Status: Active" << endl;
    }
    else {
        cout << "Status: Inactive" << endl;
    }
}
void Pensioner::updatePension() {
    double newAmount;
    cout << "\n===== UPDATE PENSION =====\n";
    cout << "Current Monthly Pension: Rs. " << monthlypen << endl;
    cout << "Enter new monthly pension amount: ";
    cin >> newAmount;
    if (newAmount > 0) {
        monthlypen = newAmount;
        cout << "Pension amount updated successfully!\n";
    }
    else {
        cout << "Invalid pension amount. Update failed.\n";
    }
}
void PensionOffice::addPayment() {
    Payment p;

    if (paymentCount >= 500) {
        cout << "Payment record limit reached!\n";
        return;
    }

    cout << "\n===== ADD PENSION PAYMENT =====\n";

    cout << "Enter Pensioner ID: ";
    cin >> p.pensionerid;

    cout << "Enter Month (1-12): ";
    cin >> p.month;

    cout << "Enter Year: ";
    cin >> p.year;

    cout << "Enter Payment Amount: ";
    cin >> p.amount;

    // Validate payment details
    if (p.pensionerid <= 0 || p.month < 1 || p.month > 12 ||
        p.year <= 0 || p.amount <= 0) {
        cout << "Invalid payment details!\n";
        return;
    }

    // Check for duplicate payment
    for (int i = 0; i < paymentCount; i++) {
        if (payments[i].pensionerid == p.pensionerid &&
            payments[i].month == p.month &&
            payments[i].year == p.year) {

            cout << "Payment for this month already exists!\n";
            return;
        }
    }

    // Append payment to file
    ofstream fout("pension.txt", ios::app);

    if (!fout) {
        cout << "Error opening payment file!\n";
        return;
    }

    fout << p.pensionerid << " "
         << p.month << " "
         << p.year << " "
         << p.amount << endl;

    fout.close();

    // Store payment in array
    payments[paymentCount] = p;
    paymentCount++;

    cout << "Payment added successfully!\n";
}
void PensionOffice::readPayment() {
    ifstream fin("pension.txt");
    if (!fin) {
        cout << "Error opening payment file!\n";
        return;
    }
    paymentCount = 0;
    while (paymentCount < 500 &&
           fin >> payments[paymentCount].pensionerid
               >> payments[paymentCount].month
               >> payments[paymentCount].year
               >> payments[paymentCount].amount) {

        paymentCount++;
    }
    fin.close();
    cout << paymentCount << " payment records loaded successfully!\n";
}
void PensionOffice::displayPayment() {
    if (paymentCount == 0) {
        cout << "No payment records available!\n";
        return;
    }
    cout << "\n================ PENSION PAYMENT RECORDS ================\n";
    cout << left
         << setw(15) << "Pensioner ID"
         << setw(10) << "Month"
         << setw(10) << "Year"
         << setw(15) << "Amount" << endl;

    cout << "---------------------------------------------------------\n";
    for (int i = 0; i < paymentCount; i++) {
        cout << left
             << setw(15) << payments[i].pensionerid
             << setw(10) << payments[i].month
             << setw(10) << payments[i].year
             << "Rs. " << fixed << setprecision(2)
             << payments[i].amount << endl;
    }
    cout << "=========================================================\n";
}
void PensionOffice::statement(int id, int month, int year) {
    bool found = false;
    double total = 0;
    cout << "\n========== MONTHLY PENSION STATEMENT ==========\n";
    cout << left
         << setw(15) << "Pensioner ID"
         << setw(10) << "Month"
         << setw(10) << "Year"
         << setw(15) << "Amount" << endl;

    cout << "------------------------------------------------\n";
    for (int i = 0; i < paymentCount; i++) {

        if (payments[i].pensionerid == id &&
            payments[i].month == month &&
            payments[i].year == year) {

            cout << left
                 << setw(15) << payments[i].pensionerid
                 << setw(10) << payments[i].month
                 << setw(10) << payments[i].year
                 << "Rs. " << fixed << setprecision(2)
                 << payments[i].amount << endl;

            total += payments[i].amount;
            found = true;
        }
    }
    if (found) {
        cout << "\nTotal Payment: Rs. " << total << endl;
    }
    else {
        cout << "No payment record found!\n";
    }
    cout << "================================================\n";
}
void PensionOffice::statement(int id, int startMonth,
                              int startYear, int endMonth,
                              int endYear) {

    bool found = false;
    double total = 0;
    int startDate = startYear * 12 + startMonth;
    int endDate = endYear * 12 + endMonth;
    if (startMonth < 1 || startMonth > 12 ||
        endMonth < 1 || endMonth > 12 ||
        startYear <= 0 || endYear <= 0 ||
        startDate > endDate) {

        cout << "Invalid date range!\n";
        return;
    }
    cout << "\n========== PENSION STATEMENT (DATE RANGE) ==========\n";
    cout << left
         << setw(15) << "Pensioner ID"
         << setw(10) << "Month"
         << setw(10) << "Year"
         << setw(15) << "Amount" << endl;

    cout << "-----------------------------------------------------\n";
    for (int i = 0; i < paymentCount; i++) {

        int paymentDate = payments[i].year * 12 + payments[i].month;

        if (payments[i].pensionerid == id &&
            paymentDate >= startDate &&
            paymentDate <= endDate) {

            cout << left
                 << setw(15) << payments[i].pensionerid
                 << setw(10) << payments[i].month
                 << setw(10) << payments[i].year
                 << "Rs. " << fixed << setprecision(2)
                 << payments[i].amount << endl;

            total += payments[i].amount;
            found = true;
        }
    }
    if (found) {
        cout << "\nTotal Payment: Rs. " << total << endl;
    }
    else {
        cout << "No payment records found in this range!\n";
    }
    cout << "=====================================================\n";
}
int main() {
    PensionOffice office;

    office.readPayment();

    int choice;

    do {
        cout << "\n===== PENSION DISBURSEMENT SYSTEM =====\n";
        cout << "1. Add Payment\n";
        cout << "2. Display All Payments\n";
        cout << "3. Monthly Statement\n";
        cout << "4. Date Range Statement\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                office.addPayment();
                break;
            case 2:
                office.displayPayment();
                break;
            case 3: {
                int id, month, year;
                cout << "Enter Pensioner ID: ";
                cin >> id;
                cout << "Enter Month: ";
                cin >> month;
                cout << "Enter Year: ";
                cin >> year;
                office.statement(id, month, year);
                break;
            }
            case 4: {
                int id, startMonth, startYear;
                int endMonth, endYear;
                cout << "Enter Pensioner ID: ";
                cin >> id;
                cout << "Enter Starting Month: ";
                cin >> startMonth;
                cout << "Enter Starting Year: ";
                cin >> startYear;
                cout << "Enter Ending Month: ";
                cin >> endMonth;
                cout << "Enter Ending Year: ";
                cin >> endYear;
                office.statement(id, startMonth, startYear,
                                 endMonth, endYear);
                break;
            }
            case 5:
                cout << "Exiting Pension Disbursement System...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);
    return 0;
}