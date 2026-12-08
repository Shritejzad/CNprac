#include <iostream>
#include <vector>
#include <string>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in a{AF_INET, htons(8085), {INADDR_ANY}}, from{};
    bind(s, (sockaddr*)&a, sizeof(a));
    cout << "UDP chat server running on port 8085.\n";

    vector<sockaddr_in> clients;
    char buf[1024];
    socklen_t len = sizeof(from);

    while (true) {
        int n = recvfrom(s, buf, sizeof(buf), 0, (sockaddr*)&from, &len);
        if (n <= 0) continue;

        auto same = [&](const sockaddr_in& c) {
            return c.sin_addr.s_addr == from.sin_addr.s_addr && c.sin_port == from.sin_port;
        };

        bool known = false;
        for (auto& c : clients) if (same(c)) known = true;
        if (!known) clients.push_back(from);
        if (string(buf, n) == "JOIN") continue;

        for (auto& c : clients)
            if (!same(c)) sendto(s, buf, n, 0, (sockaddr*)&c, sizeof(c));
    }
}
