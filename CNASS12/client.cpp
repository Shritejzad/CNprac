#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    while (true) {
        int ch;
        cout << "\n1. Audio  2. Video  0. Exit\nChoice: ";
        cin >> ch;
        if (ch == 0) break;
        if (ch != 1 && ch != 2) continue;

        string name;
        cout << "Enter filename: ";
        cin >> name;

        ifstream f(name, ios::binary | ios::ate);
        if (!f) { cout << "File not found!\n"; continue; }

        long size = f.tellg();
        f.seekg(0);

        int s = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons(8082);
        inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

        if (connect(s, (sockaddr*)&a, sizeof(a)) < 0) {
            perror("connect"); close(s); continue;
        }

        char type = ch == 1 ? '1' : '2';
        send(s, &type, 1, 0);
        send(s, &size, sizeof(size), 0);

        char b[4096];
        while (f.read(b, sizeof(b)) || f.gcount())
            send(s, b, f.gcount(), 0);

        cout << "File sent!\n";
        close(s);
        f.close();
    }
}