#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <algorithm>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

vector<int> clients;
mutex m;

void broadcastMsg(const string& msg, int sender) {
    lock_guard<mutex> lock(m);
    for (int c : clients)
        if (c != sender) send(c, msg.c_str(), msg.size(), 0);
}

void handleClient(int c) {
    char buf[1024];
    while (true) {
        int n = recv(c, buf, sizeof(buf), 0);
        if (n <= 0) break;
        broadcastMsg(string(buf, n), c);
    }
    {
        lock_guard<mutex> lock(m);
        clients.erase(remove(clients.begin(), clients.end(), c), clients.end());
    }
    close(c);
}

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8084);
    a.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "TCP chat server running on port 8084...\n";

    while (true) {
        int c = accept(s, nullptr, nullptr);
        if (c < 0) continue;
        {
            lock_guard<mutex> lock(m);
            clients.push_back(c);
        }
        cout << "Client connected\n";
        thread(handleClient, c).detach();
    }
    close(s);
}
