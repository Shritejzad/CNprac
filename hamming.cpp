#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string data;
    int h[13] = {0};

    cout << "Enter an 8-bit ASCII code: ";
    cin >> data;

    if (data.length() != 8 ||
        data.find_first_not_of("01") != string::npos) {
        cout << "Invalid input! Enter exactly 8 binary bits.\n";
        return 0;
    }

    // Place data bits in positions other than powers of 2
    int j = 0;
    for (int i = 1; i <= 12; i++) {
        if (i != 1 && i != 2 && i != 4 && i != 8) {
            h[i] = data[j++] - '0';
        }
    }

    // Calculate even parity bits
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int i = 1; i <= 12; i++) {
            if ((i & p) && i != p)
                parity ^= h[i];
        }
        h[p] = parity;
    }

    cout << "\nGenerated Hamming Code: ";
    for (int i = 1; i <= 12; i++)
        cout << h[i];
    cout << endl;

    // Simulate transmission error
    int error;
    cout << "\nEnter error position (1-12, 0 for no error): ";
    cin >> error;

    if (error < 0 || error > 12) {
        cout << "Invalid error position.\n";
        return 0;
    }

    if (error != 0)
        h[error] ^= 1;

    cout << "\nReceived Code: ";
    for (int i = 1; i <= 12; i++)
        cout << h[i];

    // Detect error using syndrome
    int syndrome = 0;

    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int i = 1; i <= 12; i++) {
            if (i & p)
                parity ^= h[i];
        }

        if (parity)
            syndrome += p;
    }

    cout << "\n\nSyndrome: " << syndrome << endl;

    if (syndrome != 0 && syndrome <= 12) {
        cout << "Error detected at position: " << syndrome;
        h[syndrome] ^= 1;
        cout << "\nError corrected successfully!";
    }
    else if (syndrome == 0) {
        cout << "No error detected.";
    }
    else {
        cout << "Error detected, but correction is not possible.";
    }

    cout << "\n\nCorrected Hamming Code: ";
    for (int i = 1; i <= 12; i++)
        cout << h[i];

    cout << "\nRecovered ASCII Data: ";
    for (int i = 1; i <= 12; i++) {
        if (i != 1 && i != 2 && i != 4 && i != 8)
            cout << h[i];
    }

    cout << endl;
    return 0;
}