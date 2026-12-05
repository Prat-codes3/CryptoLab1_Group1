#include <bits/stdc++.h>
using namespace std;

string generateToken(unsigned int seed) {
    mt19937 rng(seed);

    string token;

    for (int i = 0; i < 16; i++) {
        unsigned char byte = rng() & 0xFF;
        token += (char)byte;
    }

    return token;
}

string toHex(string token) {
    stringstream ss;

    for (unsigned char c : token) {
        ss << hex << uppercase << setw(2) << setfill('0') << (int)c << " ";
    }

    return ss.str();
}

int main() {
    long long T = time(nullptr);

    string token = generateToken((unsigned int)T);

    cout << "PASSWORD RESET TOKEN GENERATION\n";
    cout << "Generation Timestamp: " << T << endl;
    cout << "Generated Token (Hex): " << toHex(token) << endl;

    long long start = T - 300;
    long long end = T + 300;

    cout << "\nTOKEN PREDICTION ATTACK\n";
    cout << "Search Interval: " << start << " to " << end << endl;

    int tested = 0;
    bool found = false;
    long long recoveredTimestamp = 0;

    for (long long candidate = start; candidate <= end; candidate++) {
        tested++;

        string candidateToken = generateToken((unsigned int)candidate);

        if (candidateToken == token) {
            recoveredTimestamp = candidate;
            found = true;
            break;
        }
    }

    cout << "Timestamps Tested: " << tested << endl;

    if (found) {
        cout << "Recovered Timestamp: " << recoveredTimestamp << endl;

        string verifiedToken = generateToken((unsigned int)recoveredTimestamp);

        cout << "Regenerated Token (Hex): " << toHex(verifiedToken) << endl;

        cout << "Token Verification: "
             << (verifiedToken == token ? "SUCCESS" : "FAILED") << endl;
    } else {
        cout << "No matching timestamp found.\n";
    }

    return 0;
}
