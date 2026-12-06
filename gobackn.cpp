#include <iostream>
#include <vector>
using namespace std;

int main() {
    int totalFrames, windowSize, lostFrame;

    cout << "GO-BACK-N SLIDING WINDOW PROTOCOL\n";

    cout << "Enter total number of frames: ";
    cin >> totalFrames;

    cout << "Enter window size: ";
    cin >> windowSize;

    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lostFrame;

    if (totalFrames <= 0 || windowSize <= 0 ||
        windowSize > totalFrames ||
        lostFrame < 0 || lostFrame > totalFrames) {
        cout << "Invalid input!\n";
        return 0;
    }

    int base = 1;

    while (base <= totalFrames) {
        int end = min(base + windowSize - 1, totalFrames);

        cout << "\nSending window: ";
        for (int i = base; i <= end; i++) {
            cout << i << " ";
        }

        cout << "\n";

        bool error = false;

        for (int i = base; i <= end; i++) {
            cout << "Sending Frame " << i << endl;

            if (i == lostFrame) {
                cout << "Frame " << i << " lost!" << endl;
                error = true;
                break;
            }

            cout << "ACK received for Frame " << i << endl;
        }

        if (error) {
            cout << "\nTimeout occurred!";
            cout << "\nRetransmitting from Frame " << lostFrame;
            cout << " (Go-Back-N)\n";

            base = lostFrame;
            lostFrame = 0;
        } else {
            base = end + 1;
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    return 0;
}