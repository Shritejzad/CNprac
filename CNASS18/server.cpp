#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <algorithm>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0), opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in a{AF_INET, htons(8084), {INADDR_ANY}};
    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "TCP chat server running on port 8084...\n";

    vector<int> clients;
    mutex m;

    while (true) {
        int c = accept(s, nullptr, nullptr);
        {
            lock_guard<mutex> lk(m);
            clients.push_back(c);
        }
        cout << "Client connected\n";

        thread([&, c]() {
            char buf[1024];
            for (int n; (n = recv(c, buf, sizeof(buf), 0)) > 0; ) {
                lock_guard<mutex> lk(m);
                for (int x : clients)
                    if (x != c) send(x, buf, n, 0);
            }
            {
                lock_guard<mutex> lk(m);
                clients.erase(remove(clients.begin(), clients.end(), c), clients.end());
            }
            close(c);
        }).detach();
    }
}
