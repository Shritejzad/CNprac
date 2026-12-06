#include <iostream>
#include <thread>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(8085);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    string join = "JOIN";
    sendto(s, join.c_str(), join.size(), 0, (sockaddr*)&server, sizeof(server));

    thread receiver([&]() {
        char buf[1024];
        while (true) {
            int n = recv(s, buf, sizeof(buf), 0);
            if (n <= 0) break;
            cout << "\n" << string(buf, n) << "\n> " << flush;
        }
    });

    cout << "Connected. Type /exit to quit.\n";
    string msg;
    while (true) {
        cout << "> ";
        if (!getline(cin, msg) || msg == "/exit") break;
        msg = "Client: " + msg;
        sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&server, sizeof(server));
    }

    close(s);
    receiver.detach();
    return 0;
}
