
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int RATE = 1000;

struct Stay {
    int bookingNo;
    string names[20];
    int guests;
    int nights;
    bool checkedOut;
};

int main() {

    Stay s[100];
    int count = 0;
    int nextBooking = 101;
    int choice;

    do {
        cout << "\n===== HOMESTAY MANAGEMENT SYSTEM =====\n";
        cout << "1. Guest Check-in\n";
        cout << "2. View All Guests\n";
        cout << "3. Normal Bill\n";
        cout << "4. Bill With Extras\n";
        cout << "5. Group Bill\n";
        cout << "6. Guest Check-out\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

        // CHECK-IN
        case 1: {

            if (count >= 100) {
                cout << "Storage Full!\n";
                break;
            }

            cout << "\nEnter Number of Guests: ";
            cin >> s[count].guests;

            if (s[count].guests < 1 || s[count].guests > 20) {
                cout << "Enter guests between 1 and 20!\n";
                break;
            }

            for (int i = 0; i < s[count].guests; i++) {
                cout << "Enter Guest " << i + 1 << " Name: ";
                cin >> ws;
                getline(cin, s[count].names[i]);
            }

            cout << "Enter Number of Nights: ";
            cin >> s[count].nights;

            if (s[count].nights <= 0) {
                cout << "Invalid Nights!\n";
                break;
            }

            s[count].bookingNo = nextBooking;
            s[count].checkedOut = false;

            ofstream file("stays.txt", ios::app);

            if (!file) {
                cout << "File Opening Error!\n";
                break;
            }

            file << s[count].bookingNo << "|"
                 << s[count].guests << "|";

            for (int i = 0; i < s[count].guests; i++) {
                file << s[count].names[i] << "|";
            }

            file << s[count].nights << "|"
                 << RATE << "|"
                 << "Checked In\n";

            file.close();

            cout << "\n===== CHECK-IN SUCCESSFUL =====\n";
            cout << "Booking Number: " << s[count].bookingNo;
            cout << "\nTotal Guests: " << s[count].guests;
            cout << "\nTotal Nights: " << s[count].nights;
            cout << "\nRate Per Person: Rs. " << RATE;

            cout << "\nEstimated Bill: Rs. "
                 << RATE * s[count].guests * s[count].nights;

            count++;
            nextBooking++;

            break;
        }

        // VIEW GUESTS
        case 2: {

            cout << "\n===== ALL GUEST RECORDS =====\n";

            if (count == 0) {
                cout << "No Records Found!\n";
                break;
            }

            for (int i = 0; i < count; i++) {

                cout << "\nBooking Number: " << s[i].bookingNo;

                for (int j = 0; j < s[i].guests; j++) {
                    cout << "\nGuest " << j + 1 << ": "
                         << s[i].names[j];
                }

                cout << "\nTotal Guests: " << s[i].guests;
                cout << "\nNights: " << s[i].nights;
                cout << "\nRate: Rs. " << RATE;
                cout << "\nStatus: "
                     << (s[i].checkedOut ? "Checked Out" : "Checked In");

                cout << "\n-------------------------\n";
            }

            break;
        }

        // NORMAL BILL
        case 3: {

            int guests, nights;

            cout << "Enter Number of Guests: ";
            cin >> guests;

            cout << "Enter Nights: ";
            cin >> nights;

            if (guests <= 0 || nights <= 0) {
                cout << "Invalid Input!\n";
                break;
            }

            cout << "Normal Bill: Rs. "
                 << RATE * guests * nights << endl;

            break;
        }

        // BILL WITH EXTRAS
        case 4: {

            int guests, nights;
            float extras;

            cout << "Enter Number of Guests: ";
            cin >> guests;

            cout << "Enter Nights: ";
            cin >> nights;

            cout << "Enter Extra Charges: ";
            cin >> extras;

            if (guests <= 0 || nights <= 0 || extras < 0) {
                cout << "Invalid Input!\n";
                break;
            }

            cout << "Total Bill: Rs. "
                 << RATE * guests * nights + extras << endl;

            break;
        }

        // GROUP BILL
        case 5: {

            int guests, nights;
            float extras;

            cout << "Enter Number of Guests: ";
            cin >> guests;

            cout << "Enter Nights: ";
            cin >> nights;

            cout << "Enter Extra Charges: ";
            cin >> extras;

            if (guests <= 0 || nights <= 0 || extras < 0) {
                cout << "Invalid Input!\n";
                break;
            }

            cout << "Group Bill: Rs. "
                 << RATE * guests * nights + extras << endl;

            break;
        }

        // CHECK-OUT
        case 6: {

            int booking;

            cout << "\n===== GUEST CHECK-OUT =====\n";

            bool found = false;

            for (int i = 0; i < count; i++) {
                if (!s[i].checkedOut) {
                    cout << "\nBooking Number: " << s[i].bookingNo;
                    cout << "\nGuests: ";

                    for (int j = 0; j < s[i].guests; j++) {
                        cout << s[i].names[j] << " ";
                    }

                    cout << "\n";
                    found = true;
                }
            }

            if (!found) {
                cout << "No Active Bookings!\n";
                break;
            }

            cout << "\nEnter Booking Number: ";
            cin >> booking;

            int index = -1;

            for (int i = 0; i < count; i++) {
                if (s[i].bookingNo == booking &&
                    !s[i].checkedOut) {
                    index = i;
                    break;
                }
            }

            if (index == -1) {
                cout << "Invalid Booking Number!\n";
                break;
            }

            int total = RATE * s[index].guests * s[index].nights;

            cout << "\n===== FINAL BILL =====\n";
            cout << "Booking Number: " << s[index].bookingNo;
            cout << "\nTotal Guests: " << s[index].guests;
            cout << "\nTotal Nights: " << s[index].nights;
            cout << "\nRate Per Person: Rs. " << RATE;
            cout << "\nTotal Amount: Rs. " << total;

            s[index].checkedOut = true;

            cout << "\n\nCheckout Successful!\n";

            break;
        }

        case 7:
            cout << "\nThank You for Using Homestay System!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
