#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8082);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "TCP Server waiting...\n";

    while (true) {
        int c = accept(s, NULL, NULL);
        char type;
        long size;

        recv(c, &type, 1, MSG_WAITALL);
        recv(c, &size, sizeof(size), MSG_WAITALL);

        ofstream f(type == '1' ? "received.mp3" : "received.mp4", ios::binary);
        char b[4096];

        while (size > 0) {
            int n = recv(c, b, min(size, (long)sizeof(b)), 0);
            if (n <= 0) break;
            f.write(b, n);
            size -= n;
        }

        f.close();
        cout << "File received!\n";
        close(c);
    }
}