// TCP calculator client - Ubuntu WSL
#include <iostream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int choice;
    while (true) {
        cout << "\n1.Arithmetic  2.Trigonometry  0.Exit\nChoice: ";
        cin >> choice;
        if (choice == 0) break;

        int op; double x, y = 0, result;
        if (choice == 1) {
            cout << "1.Add 2.Subtract 3.Multiply 4.Divide 5.Modulus\nOperation: ";
            cin >> op;
            if (op < 1 || op > 5) { cout << "Invalid operation\n"; continue; }
            cout << "Enter two numbers: "; cin >> x >> y;
        } else if (choice == 2) {
            cout << "1.sin 2.cos 3.tan\nOperation: ";
            cin >> op;
            if (op < 1 || op > 3) { cout << "Invalid operation\n"; continue; }
            op += 5;
            cout << "Enter angle in degrees: "; cin >> x;
        } else { cout << "Invalid choice\n"; continue; }

        int s = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in a{};
        a.sin_family = AF_INET; a.sin_port = htons(8081);
        inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
        if (connect(s, (sockaddr*)&a, sizeof(a)) < 0) {
            perror("connect"); close(s); continue;
        }
        send(s, &op, sizeof(op), 0);
        send(s, &x, sizeof(x), 0);
        if (op <= 5) send(s, &y, sizeof(y), 0);
        if (recv(s, &result, sizeof(result), MSG_WAITALL) == sizeof(result))
            cout << "Result: " << result << '\n';
        close(s);
    }
}
