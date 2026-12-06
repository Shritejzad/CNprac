
#include <iostream>
#include <fstream>
using namespace std;

int main() {
    string file;
    int ch;

    cout << "Enter PCAP file: ";
    cin >> file;

    ifstream f(file, ios::binary);
    if (!f) {
        cout << "File not found!";
        return 0;
    }

    unsigned char h[24];
    f.read((char*)h, 24);

    if (f.gcount() != 24) {
        cout << "Invalid PCAP!";
        return 0;
    }

    bool le = h[0] == 0xd4;
    if (!le && h[0] != 0xa1) {
        cout << "Unsupported PCAP!";
        return 0;
    }

    auto num16 = [&](unsigned char *p) {
        return le ? p[0] | (p[1] << 8) : (p[0] << 8) | p[1];
    };

    auto num32 = [&](unsigned char *p) {
        return le ? (unsigned)p[0] | (unsigned)p[1]<<8 |
                    (unsigned)p[2]<<16 | (unsigned)p[3]<<24 :
                    (unsigned)p[0]<<24 | (unsigned)p[1]<<16 |
                    (unsigned)p[2]<<8 | p[3];
    };

    cout << "1.Ethernet  2.IP  3.TCP  4.UDP  5.All\nChoice: ";
    cin >> ch;

    if (ch < 1 || ch > 5) {
        cout << "Invalid choice!";
        return 0;
    }

    unsigned char r[16], p[65536];
    int count = 0;

    while (f.read((char*)r, 16)) {
        unsigned n = num32(r + 8);
        if (n < 14 || n > sizeof(p)) break;
        if (!f.read((char*)p, n)) break;

        int type = p[12]*256 + p[13];

        if (ch == 1 || ch == 5) {
            cout << "\nEthernet: Source MAC ";
            for (int i=6; i<12; i++)
                cout << hex << (int)p[i] << " ";
            cout << "\nDestination MAC ";
            for (int i=0; i<6; i++)
                cout << (int)p[i] << " ";
            cout << dec << endl;
        }

        if (type != 0x0800 || n < 34) continue;

        int ihl = (p[14] & 15)*4;
        if (ihl < 20 || n < 14+ihl) continue;

        int proto = p[23];

        if (ch == 2 || ch == 5) {
            cout << "\nIP: Source " << (int)p[26] << "." << (int)p[27]
                 << "." << (int)p[28] << "." << (int)p[29];
            cout << "\nDestination " << (int)p[30] << "." << (int)p[31]
                 << "." << (int)p[32] << "." << (int)p[33];
            cout << "\nTTL: " << (int)p[22] << endl;
        }

        int off = 14 + ihl;

        if (proto == 6 && n >= off+20 && (ch == 3 || ch == 5))
            cout << "\nTCP: Source Port " << num16(p+off)
                 << "\nDestination Port " << num16(p+off+2) << endl;

        if (proto == 17 && n >= off+8 && (ch == 4 || ch == 5))
            cout << "\nUDP: Source Port " << num16(p+off)
                 << "\nDestination Port " << num16(p+off+2) << endl;

        count++;
    }

    cout << "\nPackets processed: " << count << endl;
    return 0;
}
