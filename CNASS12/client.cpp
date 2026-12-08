#include <iostream>
#include <fstream>
#include <string>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    sockaddr_in a{AF_INET, htons(8082)};
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    int ch;
    while (cout << "\n1. Audio  2. Video  0. Exit\nChoice: " && cin >> ch && ch) {
        string name;
        cout << "Filename: ";
        cin >> name;

        int s = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(s, (sockaddr*)&a, sizeof(a)) == 0) {
            char type = '0' + ch, b[4096];
            send(s, &type, 1, 0);
            ifstream f(name, ios::binary);
            while (f.read(b, sizeof(b)) || f.gcount())
                send(s, b, f.gcount(), 0);
            cout << "File sent!\n";
        }
        close(s);
    }
}
