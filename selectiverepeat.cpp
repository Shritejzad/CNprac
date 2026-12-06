#include <iostream>
#include <vector>
using namespace std;

int main() {
    int totalFrames, windowSize, lostFrame;

    cout << "SELECTIVE REPEAT SLIDING WINDOW PROTOCOL\n";

    cout << "Enter total number of frames: ";
    cin >> totalFrames;

    cout << "Enter window size: ";
    cin >> windowSize;

    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lostFrame;

    if (totalFrames <= 0 || windowSize <= 0 ||
        windowSize > totalFrames ||
        lostFrame < 0 || lostFrame > totalFrames ||
        windowSize * 2 > totalFrames + 1) {
        cout << "Invalid input! Use a window size no greater than half the sequence space.\n";
        return 0;
    }

    vector<bool> acknowledged(totalFrames + 1, false);
    int base = 1;

    while (base <= totalFrames) {
        int end = min(base + windowSize - 1, totalFrames);

        cout << "\nSending window: ";

        for (int i = base; i <= end; i++) {
            if (!acknowledged[i])
                cout << i << " ";
        }

        cout << endl;

        for (int i = base; i <= end; i++) {
            if (acknowledged[i])
                continue;

            cout << "Sending Frame " << i << endl;

            if (i == lostFrame) {
                cout << "Frame " << i << " lost! No ACK received.\n";
            } else {
                cout << "ACK received for Frame " << i << endl;
                acknowledged[i] = true;
            }
        }

        // Retransmit only the lost frame
        if (lostFrame >= base && lostFrame <= end &&
            !acknowledged[lostFrame]) {

            cout << "\nTimeout for Frame " << lostFrame << endl;
            cout << "Retransmitting only Frame " << lostFrame << endl;

            cout << "ACK received for Frame " << lostFrame << endl;
            acknowledged[lostFrame] = true;
            lostFrame = 0;
        }

        while (base <= totalFrames && acknowledged[base]) {
            base++;
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    return 0;
}