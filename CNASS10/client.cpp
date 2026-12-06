// Assignment 10: TCP client (Ubuntu WSL / Linux)
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

const char *SERVER_IP = "127.0.0.1";
const int PORT = 8080;

bool sendAll(int s, const char *buf, size_t n) {
    while (n) {
        ssize_t sent = send(s, buf, n, 0);
        if (sent <= 0) return false;
        buf += sent; n -= sent;
    }
    return true;
}

bool receiveAll(int s, char *buf, size_t n) {
    while (n) {
        ssize_t r = recv(s, buf, n, 0);
        if (r <= 0) return false;
        buf += r; n -= r;
    }
    return true;
}

int connectServer() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &addr.sin_addr);
    if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Connect"); close(s); return -1;
    }
    return s;
}

int main() {
    int choice;
    do {
        cout << "\n1. Say Hello\n2. Send a file\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int s = connectServer();
            if (s < 0) continue;
            char request = '1', reply[128]{};
            sendAll(s, &request, 1);
            ssize_t n = recv(s, reply, sizeof(reply) - 1, 0);
            if (n > 0) cout << "Server: " << string(reply, n) << '\n';
            close(s);
        } else if (choice == 2) {
            string path;
            cout << "Enter file path: ";
            cin >> path;
            ifstream in(path, ios::binary | ios::ate);
            if (!in) { cout << "Cannot open file.\n"; continue; }

            streamsize size = in.tellg();
            if (size < 0 || static_cast<uint64_t>(size) > UINT32_MAX) {
                cout << "File too large (maximum 4 GB).\n"; continue;
            }
            in.seekg(0);

            int s = connectServer();
            if (s < 0) continue;
            char request = '2';
            uint32_t netSize = htonl(static_cast<uint32_t>(size));
            bool ok = sendAll(s, &request, 1) &&
                      sendAll(s, (char*)&netSize, sizeof(netSize));

            char buffer[4096];
            while (ok && in) {
                in.read(buffer, sizeof(buffer));
                streamsize n = in.gcount();
                if (n > 0) ok = sendAll(s, buffer, n);
            }
            cout << (ok ? "File sent.\n" : "Transfer failed.\n");
            close(s);
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
