#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

int main() {
    string file;
    int ch;

    cout << "Enter PCAP file path: ";
    getline(cin, file);

    cout << "\n1. Ethernet\n2. IP\n3. TCP\n4. UDP\n5. All\nChoice: ";
    cin >> ch;

    string fields, filter = "";

    if (ch == 1 || ch == 5)
        fields += " -e eth.src -e eth.dst -e eth.type";
    if (ch == 2 || ch == 5)
        fields += " -e ip.src -e ip.dst -e ip.ttl -e ip.proto";
    if (ch == 3 || ch == 5)
        fields += " -e tcp.srcport -e tcp.dstport -e tcp.seq -e tcp.ack";
    if (ch == 4 || ch == 5)
        fields += " -e udp.srcport -e udp.dstport -e udp.length -e udp.checksum";

    if (ch == 1) filter = "eth";
    else if (ch == 2) filter = "ip";
    else if (ch == 3) filter = "tcp";
    else if (ch == 4) filter = "udp";
    else if (ch != 5) {
        cout << "Invalid choice\n";
        return 0;
    }

    string cmd = "\"C:\\Program Files\\Wireshark\\tshark.exe\" -r \"" +
                 file + "\" -Y \"" + filter +
                 "\" -T fields -E header=y" + fields;

    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) {
        cout << "Could not run TShark. Check Wireshark installation.\n";
        return 1;
    }

    char line[2048];
    while (fgets(line, sizeof(line), pipe))
        cout << line;

    _pclose(pipe);
    return 0;
}
