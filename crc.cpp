#include <iostream>
#include <string>
using namespace std;

// Perform modulo-2 binary division using XOR
string mod2div(string dividend, string divisor) {
    int n = divisor.length();
    string temp = dividend;

    for (int i = 0; i <= (int)temp.length() - n; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < n; j++) {
                temp[i + j] =
                    (temp[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }

    return temp.substr(temp.length() - n + 1);
}

int main() {
    string data, generator;

    cout << "Enter 8-bit ASCII data: ";
    cin >> data;

    if (data.length() != 8 ||
        data.find_first_not_of("01") != string::npos) {
        cout << "Invalid data! Enter exactly 8 binary bits.\n";
        return 0;
    }

    cout << "Enter generator polynomial (binary): ";
    cin >> generator;

    if (generator.length() < 2 ||
        generator[0] != '1' ||
        generator.find_first_not_of("01") != string::npos) {
        cout << "Invalid generator polynomial.\n";
        return 0;
    }

    // Append zeros to the original data
    string appendedData = data + string(generator.length() - 1, '0');

    // Calculate CRC remainder
    string remainder = mod2div(appendedData, generator);

    // Generate transmitted codeword
    string codeword = data + remainder;

    cout << "\nOriginal Data: " << data;
    cout << "\nCRC Remainder: " << remainder;
    cout << "\nTransmitted Codeword: " << codeword << endl;

    // Simulate transmission error
    int error;
    cout << "\nEnter error position (1-"
         << codeword.length() << ", 0 for no error): ";
    cin >> error;

    if (error < 0 || error > (int)codeword.length()) {
        cout << "Invalid error position.\n";
        return 0;
    }

    string received = codeword;

    if (error != 0)
        received[error - 1] =
            (received[error - 1] == '0') ? '1' : '0';

    cout << "\nReceived Codeword: " << received;

    // Check received data using CRC
    string check = mod2div(received, generator);

    cout << "\nReceiver Remainder: " << check;

    bool errorDetected = (check.find('1') != string::npos);

    if (errorDetected)
        cout << "\n\nError detected during transmission!";
    else
        cout << "\n\nNo error detected. Data received successfully.";

    cout << endl;
    return 0;
}