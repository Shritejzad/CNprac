#include <iostream>
#include <cmath>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0), opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in a{AF_INET, htons(8081), {INADDR_ANY}};
    bind(s, (sockaddr*)&a, sizeof(a));
    listen(s, 5);
    cout << "Listening on 8081...\n";

    while (true) {
        int c = accept(s, nullptr, nullptr);
        double d[3], r = 0;
        if (recv(c, d, sizeof(d), MSG_WAITALL) == sizeof(d)) {
            int op = d[0];
            double x = d[1], y = d[2], rad = x * M_PI / 180;
            if (op == 1) r = x + y;
            else if (op == 2) r = x - y;
            else if (op == 3) r = x * y;
            else if (op == 4) r = y ? x / y : 0;
            else if (op == 5) r = fmod(x, y);
            else if (op == 6) r = sin(rad);
            else if (op == 7) r = cos(rad);
            else if (op == 8) r = tan(rad);
            send(c, &r, sizeof(r), 0);
        }
        close(c);
    }
}
