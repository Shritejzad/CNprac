#include <iostream>
#include <thread>
#include <string>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in srv{AF_INET, htons(8085)};
    inet_pton(AF_INET, "127.0.0.1", &srv.sin_addr);

    sendto(s, "JOIN", 4, 0, (sockaddr*)&srv, sizeof(srv));
    cout << "Connected. Type /exit to quit.\n";

    thread([&]() {
        char buf[1024];
        for (int n; (n = recv(s, buf, sizeof(buf), 0)) > 0; )
            cout << "\n" << string(buf, n) << "\n> " << flush;
    }).detach();

    for (string msg; cout << "> " && getline(cin, msg) && msg != "/exit"; ) {
        msg = "Client: " + msg;
        sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&srv, sizeof(srv));
    }
    close(s);
}
