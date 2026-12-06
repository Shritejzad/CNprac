#include <iostream>
#include <thread>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8084);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    if (connect(s, (sockaddr*)&a, sizeof(a)) < 0) {
        cerr << "Connection failed\n";
        close(s);
        return 1;
    }

    cout << "Connected. Type /exit to quit.\n";

    thread receiver([&]() {
        char buf[1024];
        while (true) {
            int n = recv(s, buf, sizeof(buf), 0);
            if (n <= 0) break;
            cout << "\n" << string(buf, n) << "\n> " << flush;
        }
    });

    string msg;
    while (true) {
        cout << "> ";
        if (!getline(cin, msg) || msg == "/exit") break;
        msg += '\n';
        if (send(s, msg.c_str(), msg.size(), 0) <= 0) break;
    }

    shutdown(s, SHUT_RDWR);
    close(s);
    receiver.detach();
    return 0;
}
