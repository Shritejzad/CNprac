#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in a{AF_INET, htons(8083), {INADDR_ANY}}, c{};
    bind(s, (sockaddr*)&a, sizeof(a));
    cout << "UDP Server waiting...\n";

    while (true) {
        socklen_t len = sizeof(c);
        char type, b[1028];
        recvfrom(s, &type, 1, 0, (sockaddr*)&c, &len);

        string name = type == '1' ? "script" : type == '2' ? "text" : type == '3' ? "audio" : "video";
        ofstream f("received_" + name, ios::binary);

        for (unsigned exp = 0, seq; ; ) {
            int n = recvfrom(s, b, sizeof(b), 0, (sockaddr*)&c, &len);
            if (n < 4) continue;
            memcpy(&seq, b, 4);
            seq = ntohl(seq);

            unsigned ack = htonl(seq);
            sendto(s, &ack, 4, 0, (sockaddr*)&c, len);

            if (seq == exp) {
                if (n == 4) break;
                f.write(b + 4, n - 4);
                exp++;
            }
        }
        cout << "File received: received_" << name << "\n";
    }
}
