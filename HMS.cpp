
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Structure
struct Stay {
    string name;
    int nights;
    float rate;
};

// Function 1: Normal bill
float bill(int nights, float rate) {
    return nights * rate;
}

// Function 2: Bill with extras
float bill(int nights, float rate, float extras) {
    return (nights * rate) + extras;
}

// Function 3: Group bill
float bill(int nights, float rate, int guests, float extras) {
    return (nights * rate * guests) + extras;
}

int main() {

    Stay s[100];
    int count = 0;
    int choice;

    do {
        cout << "\n===== HOMESTAY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Guest Check-in\n";
        cout << "2. View All Guests\n";
        cout << "3. Normal Bill\n";
        cout << "4. Bill With Extras\n";
        cout << "5. Group Bill\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1: {
            if (count >= 100) {
                cout << "Storage is full!\n";
                break;
            }

            cout << "\nEnter Guest Name: ";
            cin >> ws;
            getline(cin, s[count].name);

            cout << "Enter Number of Nights: ";
            cin >> s[count].nights;

            cout << "Enter Rate Per Night: ";
            cin >> s[count].rate;

            ofstream file("stays.txt", ios::app);

            if (!file) {
                cout << "File opening error!\n";
                break;
            }

            file << s[count].name << "|"
                 << s[count].nights << "|"
                 << s[count].rate << "\n";

            file.close();

            count++;

            cout << "\nGuest Check-in Saved Successfully!\n";
            break;
        }

        case 2: {
            ifstream file("stays.txt");

            if (!file) {
                cout << "\nNo guest records found!\n";
                break;
            }

            string line;
            int record = 1;

            cout << "\n===== ALL GUEST RECORDS =====\n";

            while (getline(file, line)) {
                cout << record << ". " << line << endl;
                record++;
            }

            file.close();
            break;
        }

        case 3: {
            int nights;
            float rate;

            cout << "\nEnter Nights: ";
            cin >> nights;

            cout << "Enter Rate Per Night: ";
            cin >> rate;

            cout << "Normal Bill = Rs. "
                 << bill(nights, rate) << endl;
            break;
        }

        case 4: {
            int nights;
            float rate, extras;

            cout << "\nEnter Nights: ";
            cin >> nights;

            cout << "Enter Rate Per Night: ";
            cin >> rate;

            cout << "Enter Extra Charges: ";
            cin >> extras;

            cout << "Total Bill = Rs. "
                 << bill(nights, rate, extras) << endl;
            break;
        }

        case 5: {
            int nights, guests;
            float rate, extras;

            cout << "\nEnter Number of Guests: ";
            cin >> guests;

            cout << "Enter Nights: ";
            cin >> nights;

            cout << "Enter Rate Per Night: ";
            cin >> rate;

            cout << "Enter Extra Charges: ";
            cin >> extras;

            cout << "Group Total Bill = Rs. "
                 << bill(nights, rate, guests, extras)
                 << endl;
            break;
        }

        case 6:
            cout << "\nThank You for Using Homestay System!\n";
            break;

        default:
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}

