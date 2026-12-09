#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int choice;
    cout << "1. URL to IP\n2. IP to URL\nChoice: ";
    cin >> choice;

    char input[256];
    cout << (choice == 1 ? "Enter URL: " : "Enter IP: ");
    cin >> input;

    if (choice == 1) {
        hostent* host = gethostbyname(input);
        if (host != nullptr) {
            in_addr* addr = (in_addr*)host->h_addr_list[0];
            cout << "IP: " << inet_ntoa(*addr) << '\n';
        } else {
            cout << "DNS lookup failed\n";
        }
    }
    else if (choice == 2) {
        unsigned long ip = inet_addr(input);
        if (ip != INADDR_NONE) {
            hostent* host = gethostbyaddr((const char*)&ip, sizeof(ip), AF_INET);
            if (host != nullptr)
                cout << "URL: " << host->h_name << '\n';
            else
                cout << "Reverse DNS record not found\n";
        } else {
            cout << "Invalid IP address\n";
        }
    }
    else {
        cout << "Invalid choice\n";
    }

    WSACleanup();
    return 0;
}
