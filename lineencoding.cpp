#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;
    int choice, level = 1;
    cout << "Binary data & choice (1:Unipolar 2:Polar 3:NRZ-I 4:AMI 5:Manchester 6:Diff Manchester): ";
    cin >> data >> choice;

    cout << "Output: ";
    for (char b : data) {
        if (choice == 1) cout << (b == '1' ? "+V " : "0 ");
        else if (choice == 2) cout << (b == '1' ? "+V " : "-V ");
        else if (choice == 3) {
            if (b == '1') level = -level;
            cout << (level > 0 ? "+V " : "-V ");
        } else if (choice == 4) {
            if (b == '1') { cout << (level > 0 ? "+V " : "-V "); level = -level; }
            else cout << "0 ";
        } else if (choice == 5) cout << (b == '1' ? "-V +V " : "+V -V ");
        else if (choice == 6) {
            if (b == '0') level = -level;
            cout << (level > 0 ? "+V -V " : "-V +V ");
            level = -level;
        }
    }
}
