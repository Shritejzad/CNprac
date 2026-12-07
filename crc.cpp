#include <iostream>
#include <string>
using namespace std;

string mod2div(string div, string gen) {
    int n = gen.size();
    for (int i = 0; i <= (int)div.size() - n; i++)
        if (div[i] == '1')
            for (int j = 0; j < n; j++)
                div[i + j] = (div[i + j] == gen[j]) ? '0' : '1';
    return div.substr(div.size() - n + 1);
}

int main() {
    string data, gen;
    int err;
    cout << "Data (8-bit) & Generator: ";
    cin >> data >> gen;

    string rem = mod2div(data + string(gen.size() - 1, '0'), gen);
    string code = data + rem;
    cout << "Remainder: " << rem << "\nCodeword: " << code << "\nError pos (0=none): ";
    cin >> err;

    if (err > 0) code[err - 1] ^= 1; // Flip bit

    string check = mod2div(code, gen);
    cout << "Received: " << code << "\nCheck Remainder: " << check << "\n";
    cout << (check.find('1') != string::npos ? "Error detected!" : "No error.");
}
