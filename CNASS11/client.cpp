#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    sockaddr_in a{AF_INET, htons(8081)};
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);

    int ch, op;
    double d[3];
    while (cout << "\n1.Arithmetic  2.Trig  0.Exit\nChoice: " && cin >> ch && ch) {
        if (ch == 1) {
            cout << "1.Add 2.Sub 3.Mul 4.Div 5.Mod: ";
            cin >> op >> d[1] >> d[2];
        } else {
            cout << "1.sin 2.cos 3.tan & angle: ";
            cin >> op >> d[1];
            op += 5;
        }
        d[0] = op;

        int s = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(s, (sockaddr*)&a, sizeof(a)) == 0) {
            send(s, d, sizeof(d), 0);
            if (recv(s, d, sizeof(double), 0) > 0) cout << "Result: " << d[0] << "\n";
        }
        close(s);
    }
}
