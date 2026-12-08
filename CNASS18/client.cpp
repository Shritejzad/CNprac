#include <iostream>
#include <thread>
#include <string>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{AF_INET, htons(8084)};
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    connect(s, (sockaddr*)&a, sizeof(a));
    cout << "Connected. Type /exit to quit.\n";

    thread([&]() {
        char buf[1024];
        for (int n; (n = recv(s, buf, sizeof(buf), 0)) > 0; )
            cout << "\n" << string(buf, n) << "\n> " << flush;
    }).detach();

    for (string msg; cout << "> " && getline(cin, msg) && msg != "/exit"; ) {
        msg += '\n';
        if (send(s, msg.c_str(), msg.size(), 0) <= 0) break;
    }

    shutdown(s, SHUT_RDWR);
    close(s);
}
