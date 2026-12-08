#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8); 
    string data, hdr, hi, mid, lo;
    int choice, level = 1;
    vector<int> sig;

    cout << "Binary data & choice (1:Unipolar 2:Polar 3:NRZ-I 4:AMI 5:Manchester 6:Diff Manchester): ";
    cin >> data >> choice;

    for (char b : data) {
        if (choice == 1) sig.push_back(b == '1' ? 1 : 0);
        else if (choice == 2) sig.push_back(b == '1' ? 1 : -1);
        else if (choice == 3) { if (b == '1') level = -level; sig.push_back(level); }
        else if (choice == 4) { if (b == '1') { sig.push_back(level); level = -level; } else sig.push_back(0); }
        else if (choice == 5) { sig.push_back(b == '1' ? -1 : 1); sig.push_back(b == '1' ? 1 : -1); }
        else if (choice == 6) { if (b == '0') level = -level; sig.push_back(level); level = -level; sig.push_back(level); }
    }

    int w = (choice >= 5) ? 2 : 4;
    for (char b : data) hdr += "  " + string(1, b) + "  ";
    auto rep = [](string s, int n) { string r; while (n--) r += s; return r; };

    for (int i = 0; i < (int)sig.size(); i++) {
        int c = sig[i], p = (i > 0) ? sig[i - 1] : c;
        hi  += (c == p ? (c ==  1 ? "─" : " ") : (c ==  1 ? "┌" : (p ==  1 ? "┐" : " "))) + rep(c ==  1 ? "─" : " ", w);
        mid += (c == p ? (c ==  0 ? "─" : " ") : (c ==  0 ? (p > 0 ? "└" : "┌") : (p == 0 ? (c > 0 ? "┘" : "┐") : "│"))) + rep(c == 0 ? "─" : " ", w);
        lo  += (c == p ? (c == -1 ? "─" : " ") : (c == -1 ? "└" : (p == -1 ? "┘" : " "))) + rep(c == -1 ? "─" : " ", w);
    }

    cout << "\nBits:  " << hdr
         << "\n +V │ " << hi
         << "\n  0 │ " << mid
         << "\n -V │ " << lo << "\n";
}
