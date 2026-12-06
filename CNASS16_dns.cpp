#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main() {
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);

    int choice;
    cout << "1. URL to IP\n2. IP to URL\nChoice: ";
    cin >> choice;

    char input[256], output[NI_MAXHOST];

    cout << (choice == 1 ? "Enter URL: " : "Enter IP: ");
    cin >> input;

    if (choice == 1) {
        addrinfo hints{}, *result;
        hints.ai_family = AF_INET;

        if (getaddrinfo(input, nullptr, &hints, &result) == 0) {
            auto addr = (sockaddr_in*)result->ai_addr;
            inet_ntop(AF_INET, &addr->sin_addr, output, sizeof(output));
            cout << "IP: " << output << '\n';
            freeaddrinfo(result);
        } else cout << "DNS lookup failed\n";
    }
    else if (choice == 2) {
        sockaddr_in addr{};
        addr.sin_family = AF_INET;

        if (inet_pton(AF_INET, input, &addr.sin_addr) == 1 &&
            getnameinfo((sockaddr*)&addr, sizeof(addr), output,
                        sizeof(output), nullptr, 0, NI_NAMEREQD) == 0)
            cout << "URL: " << output << '\n';
        else cout << "Reverse DNS record not found\n";
    }
    else cout << "Invalid choice\n";

    WSACleanup();
    return 0;
}
