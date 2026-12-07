#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;
    int h[13] = {0}, err, syn = 0, j = 0;
    cout << "8-bit data: ";
    cin >> data;

    // Place data bits (skip powers of 2: i & (i - 1) == 0)
    for (int i = 1; i <= 12; i++)
        if (i & (i - 1)) h[i] = data[j++] - '0';

    // Calculate and print parity bits
    cout << "Parity bits (P1, P2, P4, P8): ";
    for (int p : {1, 2, 4, 8}) {
        for (int i = 1; i <= 12; i++)
            if ((i & p) && i != p) h[p] ^= h[i];
        cout << h[p] << " ";
    }

    cout << "\nHamming Code: ";
    for (int i = 1; i <= 12; i++) cout << h[i];

    cout << "\nError pos (0=none): ";
    cin >> err;
    if (err > 0) h[err] ^= 1;

    // Detect & fix error via syndrome
    for (int p : {1, 2, 4, 8}) {
        int parity = 0;
        for (int i = 1; i <= 12; i++)
            if (i & p) parity ^= h[i];
        if (parity) syn += p;
    }

    if (syn > 0 && syn <= 12) {
        cout << "Error at pos " << syn << " fixed!\n";
        h[syn] ^= 1;
    } else cout << (syn ? "Uncorrectable error!\n" : "No error.\n");

    cout << "Recovered Data: ";
    for (int i = 1; i <= 12; i++)
        if (i & (i - 1)) cout << h[i];
}
