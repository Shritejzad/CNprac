#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int total, win, lost, base = 1;
    cout << "Total frames, Window size, Lost frame (0=none): ";
    cin >> total >> win >> lost;

    vector<bool> ack(total + 1, false);

    while (base <= total) {
        int end = min(base + win - 1, total);
        cout << "\nWindow: ";
        for (int i = base; i <= end; i++)
            if (!ack[i]) cout << i << " ";
        cout << "\n";

        for (int i = base; i <= end; i++) {
            if (ack[i]) continue;
            cout << "Sending Frame " << i << "\n";
            if (i == lost) cout << "Frame " << i << " lost!\n";
            else { cout << "ACK " << i << "\n"; ack[i] = true; }
        }

        if (lost >= base && lost <= end && !ack[lost]) {
            cout << "Timeout -> Retransmitting Frame " << lost << "\nACK " << lost << "\n";
            ack[lost] = true;
            lost = 0;
        }

        while (base <= total && ack[base]) base++;
    }
    cout << "\nAll frames transmitted!\n";
}
