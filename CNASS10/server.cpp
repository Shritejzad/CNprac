// Assignment 10: TCP server (Ubuntu WSL / Linux)
#include <iostream>
#include <fstream>
#include <cstdint>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

const int PORT = 8080;

bool receiveAll(int s, char *buf, size_t n) {
    while (n) {
        ssize_t r = recv(s, buf, n, 0);
        if (r <= 0) return false;
        buf += r; n -= r;
    }
    return true;
}

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(server, (sockaddr*)&addr, sizeof(addr)) < 0 ||
        listen(server, 5) < 0) {
        perror("Server setup"); return 1;
    }

    cout << "TCP server listening on port " << PORT << "...\n";
    while (true) {
        int client = accept(server, nullptr, nullptr);
        if (client < 0) { perror("accept"); continue; }

        char choice;
        if (!receiveAll(client, &choice, 1)) { close(client); continue; }

        if (choice == '1') {
            const char reply[] = "Hello from server!";
            send(client, reply, sizeof(reply) - 1, 0);
            cout << "Hello request served.\n";
        } else if (choice == '2') {
            uint32_t netSize;
            if (receiveAll(client, (char*)&netSize, sizeof(netSize))) {
                uint32_t remaining = ntohl(netSize);
                ofstream out("received_file.bin", ios::binary);
                char buffer[4096];
                bool ok = out.is_open();
                while (ok && remaining) {
                    size_t chunk = min<size_t>(remaining, sizeof(buffer));
                    if (!receiveAll(client, buffer, chunk)) { ok = false; break; }
                    out.write(buffer, chunk);
                    remaining -= chunk;
                }
                out.close();
                if (ok) cout << "File received: received_file.bin\n";
                else cout << "File transfer failed.\n";
            }
        } else {
            cout << "Unknown request.\n";
        }
        close(client);
    }
    close(server);
    return 0;
}
