#include <iostream>
#include <fstream>
#include <string>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    sockaddr_in addr{AF_INET, htons(8080)};
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    int choice;
    while (cout << "\n1. Say Hello  2. Send file  0. Exit\nChoice: " && cin >> choice && choice != 0) {
        int s = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) { close(s); continue; }

        char req = '0' + choice, buf[4096];
        send(s, &req, 1, 0);

        if (choice == 1) {
            int n = recv(s, buf, sizeof(buf) - 1, 0);
            if (n > 0) cout << "Server: " << string(buf, n) << "\n";
        } else if (choice == 2) {
            string path;
            cout << "File path: ";
            cin >> path;
            ifstream in(path, ios::binary);
            while (in.read(buf, sizeof(buf)) || in.gcount() > 0) {
                send(s, buf, in.gcount(), 0);
                if (!in) break;
            }
            cout << "File sent.\n";
        }
        close(s);
    }
}
