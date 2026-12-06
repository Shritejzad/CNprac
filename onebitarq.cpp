
#include <iostream>
using namespace std;

int main() {
    int totalFrames, lostFrame;

    cout << "ONE-BIT ARQ (STOP-AND-WAIT) PROTOCOL\n";

    cout << "Enter total number of frames: ";
    cin >> totalFrames;

    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lostFrame;

    if (totalFrames <= 0 || lostFrame < 0 || lostFrame > totalFrames) {
        cout << "Invalid input!\n";
        return 0;
    }

    for (int i = 1; i <= totalFrames; i++) {
        cout << "\nSending Frame " << i << endl;

        if (i == lostFrame) {
            cout << "Frame " << i << " lost!" << endl;
            cout << "Timeout occurred!" << endl;
            cout << "Retransmitting Frame " << i << endl;
            cout << "ACK received for Frame " << i << endl;
            lostFrame = 0;
        }
        else {
            cout << "ACK received for Frame " << i << endl;
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    return 0;
}
