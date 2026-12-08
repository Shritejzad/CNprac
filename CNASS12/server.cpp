#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0), opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in a{AF_INET, htons(8082), {INADDR_ANY}};
    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "TCP Server waiting...\n";

    while (true) {
        int c = accept(s, nullptr, nullptr);
        char type, b[4096];
        if (recv(c, &type, 1, 0) > 0) {
            ofstream f(type == '1' ? "received.mp3" : "received.mp4", ios::binary);
            int n;
            while ((n = recv(c, b, sizeof(b), 0)) > 0)
                f.write(b, n);
            cout << "File received!\n";
        }
        close(c);
    }
}
