#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0), ch;
    sockaddr_in a{AF_INET, htons(8083)};
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    timeval tv{1, 0};
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    while (cout << "\n1.Script  2.Text  3.Audio  4.Video  0.Exit\nChoice: " && cin >> ch && ch) {
        string name;
        cout << "Filename: ";
        cin >> name;
        ifstream f(name, ios::binary);

        char type = '0' + ch, b[1028];
        sendto(s, &type, 1, 0, (sockaddr*)&a, sizeof(a));

        for (unsigned seq = 0, ack; ; seq++) {
            f.read(b + 4, 1024);
            int n = f.gcount();
            unsigned id = htonl(seq);
            memcpy(b, &id, 4);

            while (true) {
                sendto(s, b, n + 4, 0, (sockaddr*)&a, sizeof(a));
                if (recvfrom(s, &ack, 4, 0, nullptr, nullptr) == 4 && ntohl(ack) == seq) break;
            }
            if (n == 0) break;
        }
        cout << "File sent!\n";
    }
}
