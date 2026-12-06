
#include <iostream>
#include <cmath>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8081);
    a.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Calculator server listening on 8081...\n";

    while (true) {
        int c = accept(s, nullptr, nullptr);
        if (c < 0) continue;

        int op;
        double x, y = 0, result = 0;

        if (recv(c, &op, sizeof(op), MSG_WAITALL) != sizeof(op) ||
            recv(c, &x, sizeof(x), MSG_WAITALL) != sizeof(x)) {
            close(c);
            continue;
        }

        if (op <= 5) {
            if (recv(c, &y, sizeof(y), MSG_WAITALL) != sizeof(y)) {
                close(c);
                continue;
            }
        }

        switch (op) {
            case 1: result = x + y; break;
            case 2: result = x - y; break;
            case 3: result = x * y; break;
            case 4: result = y != 0 ? x / y : 0; break;
            case 5: result = fmod(x, y); break;
            case 6: result = sin(x * M_PI / 180); break;
            case 7: result = cos(x * M_PI / 180); break;
            case 8: result = tan(x * M_PI / 180); break;
            default: result = 0;
        }

        send(c, &result, sizeof(result), 0);
        close(c);
    }
}
