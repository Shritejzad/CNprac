#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in a{}, client{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8083);
    a.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&a, sizeof(a));
    cout << "UDP Server waiting...\n";

    while (true) {
        socklen_t len = sizeof(client);
        char type;
        recvfrom(s, &type, 1, 0, (sockaddr*)&client, &len);

        string name = type == '1' ? "script" :
                      type == '2' ? "text" :
                      type == '3' ? "audio" : "video";

        ofstream f("received_" + name, ios::binary);
        char b[1028];
        unsigned int expected = 0, seq;

        while (true) {
            int n = recvfrom(s, b, sizeof(b), 0, (sockaddr*)&client, &len);
            if (n < 4) continue;

            memcpy(&seq, b, 4);
            seq = ntohl(seq);

            if (seq == expected) {
                if (n == 4) {
                    unsigned int ack = htonl(seq);
                    sendto(s, &ack, 4, 0, (sockaddr*)&client, len);
                    break;
                }
                f.write(b + 4, n - 4);
                expected++;
            }

            unsigned int ack = htonl(seq);
            sendto(s, &ack, 4, 0, (sockaddr*)&client, len);
        }

        f.close();
        cout << "File received: received_" << name << "\n";
    }
}