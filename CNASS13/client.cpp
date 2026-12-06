#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8083);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    timeval tv{1, 0};
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    while (true) {
        int ch;
        cout << "\n1.Script  2.Text  3.Audio  4.Video  0.Exit\nChoice: ";
        cin >> ch;
        if (ch == 0) break;
        if (ch < 1 || ch > 4) continue;

        string name;
        cout << "Enter filename: ";
        cin >> name;
        ifstream f(name, ios::binary);
        if (!f) { cout << "File not found!\n"; continue; }

        char type = '0' + ch;
        sendto(s, &type, 1, 0, (sockaddr*)&a, sizeof(a));

        char b[1028], data[1024];
        unsigned int seq = 0;

        while (true) {
            f.read(data, 1024);
            int n = f.gcount();

            unsigned int id = htonl(seq);
            memcpy(b, &id, 4);
            memcpy(b + 4, data, n);

            bool ok = false;
            while (!ok) {
                sendto(s, b, n + 4, 0, (sockaddr*)&a, sizeof(a));
                unsigned int ack;
                int r = recvfrom(s, &ack, 4, 0, NULL, NULL);
                if (r == 4 && ntohl(ack) == seq) ok = true;
            }

            if (n == 0) break;
            seq++;
        }

        cout << "File sent!\n";
        f.close();
    }
}