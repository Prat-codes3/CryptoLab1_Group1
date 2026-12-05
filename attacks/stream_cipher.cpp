#include <bits/stdc++.h>
using namespace std;

string encryptDecrypt(string text, unsigned int seed) {
    mt19937 rng(seed);
    string result = text;

    for (int i = 0; i < result.size(); i++) {
        unsigned char key = rng() & 0xFF;
        result[i] = result[i] ^ key;
    }

    return result;
}

string toHex(string text) {
    stringstream ss;

    for (unsigned char c : text) {
        ss << hex << uppercase << setw(2) << setfill('0') << (int)c << " ";
    }

    return ss.str();
}

int main() {
    mt19937 gen(random_device{}());

    string message = "Hello MT19937";

    unsigned int testSeed = 12345;

    string encrypted = encryptDecrypt(message, testSeed);
    string decrypted = encryptDecrypt(encrypted, testSeed);

    cout << "ENCRYPTION AND DECRYPTION TEST\n";
    cout << "Original Message: " << message << endl;
    cout << "Encrypted (Hex): " << toHex(encrypted) << endl;
    cout << "Decrypted Message: " << decrypted << endl;

    uniform_int_distribution<int> prefixLength(5, 20);
    uniform_int_distribution<int> printable(32, 126);
    uniform_int_distribution<int> seedDistribution(0, 65535);

    string plaintext;

    int len = prefixLength(gen);

    for (int i = 0; i < len; i++) {
        plaintext += (char)printable(gen);
    }

    plaintext += "AAAAAAAAAAAAAA";

    unsigned int originalSeed = seedDistribution(gen);

    string ciphertext = encryptDecrypt(plaintext, originalSeed);

    cout << "\nMT19937 STREAM CIPHER ATTACK\n";
    cout << "Original Seed: " << originalSeed << endl;
    cout << "Plaintext: " << plaintext << endl;
    cout << "Ciphertext (Hex): " << toHex(ciphertext) << endl;

    cout << "\nBrute-forcing all 65536 possible seeds...\n";

    bool found = false;
    unsigned int recoveredSeed = 0;
    string recoveredPlaintext;

    for (unsigned int seed = 0; seed <= 65535; seed++) {
        string candidate = encryptDecrypt(ciphertext, seed);

        if (candidate.find("AAAAAAAAAAAAAA") != string::npos) {
            recoveredSeed = seed;
            recoveredPlaintext = candidate;
            found = true;
            break;
        }
    }

    if (found) {
        cout << "\nSEED RECOVERED SUCCESSFULLY\n";
        cout << "Recovered Seed: " << recoveredSeed << endl;
        cout << "Recovered Plaintext: " << recoveredPlaintext << endl;

        string verification = encryptDecrypt(ciphertext, recoveredSeed);

        cout << "Full Decryption Verified: "
             << (verification == plaintext ? "YES" : "NO") << endl;

        cout << "Known Sequence Found: "
             << (verification.find("AAAAAAAAAAAAAA") != string::npos ? "YES" : "NO") << endl;
    } else {
        cout << "No matching seed found.\n";
    }

    return 0;
}