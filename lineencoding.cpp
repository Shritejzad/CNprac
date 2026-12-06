#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;
    int choice;
    cout << "Enter binary data: ";
    cin >> data;
    cout << "\nLine Encoding Techniques\n1. Unipolar NRZ\n2. Polar NRZ\n3. NRZ Inverted (NRZ-I)\n4. Bipolar Encoding (AMI)\n5. Manchester Encoding\n6. Differential Manchester Encoding\n\nEnter your choice: ";
    cin >> choice;
    int level = 1;
    cout << "\nEncoded Output: ";
    switch (choice) {
        case 1:
            for (char bit : data)
                cout << (bit == '1' ? "+V " : "0 ");
            break;
        case 2:
            for (char bit : data)
                cout << (bit == '1' ? "+V " : "-V ");
            break;
        case 3:
            for (char bit : data) {
                if (bit == '1')
                    level = -level;
                cout << (level == 1 ? "+V " : "-V ");
            }
            break;
        case 4:
            for (char bit : data) {
                if (bit == '1') {
                    cout << (level == 1 ? "+V " : "-V ");
                    level = -level;
                } else
                    cout << "0 ";
            }
            break;
        case 5:
            for (char bit : data) {
                if (bit == '1')
                    cout << "-V +V ";
                else
                    cout << "+V -V ";
            }
            break;
        case 6:
            for (char bit : data) {
                if (bit == '0')
                    level = -level;
                cout << (level == 1 ? "+V " : "-V ");
                level = -level;
                cout << (level == 1 ? "+V " : "-V ");
            }
            break;
        default:
            cout << "Invalid choice!";
    }
    cout << endl;
    return 0;
}