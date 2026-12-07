#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int total, win, lost, base = 1;
    cout << "Total frames, Window size, Lost frame (0=none): ";
    cin >> total >> win >> lost;

    while (base <= total) {
        int end = min(base + win - 1, total);
        cout << "\nWindow: ";
        for (int i = base; i <= end; i++) cout << i << " ";
        cout << "\n";

        bool err = false;
        for (int i = base; i <= end; i++) {
            cout << "Sending Frame " << i << "\n";
            if (i == lost) {
                cout << "Frame " << i << " lost! Timeout -> Retransmitting from " << lost << "\n";
                base = lost;
                lost = 0;
                err = true;
                break;
            }
            cout << "ACK " << i << "\n";
        }
        if (!err) base = end + 1;
    }
    cout << "\nAll frames transmitted!\n";
}
