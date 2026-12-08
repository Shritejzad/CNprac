#include <iostream>
#include <fstream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0), opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{AF_INET, htons(8080), {INADDR_ANY}};
    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 5);
    cout << "Listening on port 8080...\n";

    while (true) {
        int client = accept(server, nullptr, nullptr);
        char req, buf[4096];
        if (recv(client, &req, 1, 0) > 0) {
            if (req == '1') {
                send(client, "Hello from server!", 18, 0);
                cout << "Hello served.\n";
            } else if (req == '2') {
                ofstream out("received_file.bin", ios::binary);
                int n;
                while ((n = recv(client, buf, sizeof(buf), 0)) > 0)
                    out.write(buf, n);
                cout << "File received: received_file.bin\n";
            }
        }
        close(client);
    }
}
