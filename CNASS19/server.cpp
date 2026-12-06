#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int s;
vector<sockaddr_in> clients;
mutex m;

bool same(const sockaddr_in& a, const sockaddr_in& b) {
    return a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port;
}

void receiveMessages() {
    char buf[1024];
    while (true) {
        sockaddr_in from{};
        socklen_t len = sizeof(from);
        int n = recvfrom(s, buf, sizeof(buf), 0, (sockaddr*)&from, &len);
        if (n <= 0) continue;

        string msg(buf, n);
        lock_guard<mutex> lock(m);

        bool found = false;
        for (auto& c : clients) if (same(c, from)) found = true;
        if (!found) clients.push_back(from);
        if (msg == "JOIN") continue;

        for (auto& c : clients)
            if (!same(c, from))
                sendto(s, msg.c_str(), msg.size(), 0, (sockaddr*)&c, sizeof(c));
    }
}

int main() {
    s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8085);
    a.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (sockaddr*)&a, sizeof(a)) < 0) {
        perror("bind"); close(s); return 1;
    }

    cout << "UDP chat server running on port 8085.\n";
    thread t(receiveMessages);
    cout << "Press Enter to stop server.\n";
    cin.get();
    close(s);
    t.detach();
}
