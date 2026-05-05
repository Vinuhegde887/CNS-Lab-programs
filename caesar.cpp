#include <iostream>
#include <string>
#include <vector>
#include <cctype>
using namespace std;

#define SIZE 100

// ================= Caesar Cipher =================
void caesarEncrypt(string &text, int shift) {
    for (char &ch : text) {
        if (isalpha(ch)) {
            char base = islower(ch) ? 'a' : 'A';
            ch = ((ch - base + shift) % 26) + base;
        }
    }
}

void caesarDecrypt(string &text, int shift) {
    caesarEncrypt(text, 26 - (shift % 26));
}

// ================= Playfair Cipher =================
char matrix[5][5];
int pos[26][2];

void generateKeyMatrix(string key) {
    vector<bool> used(26, false);
    used['J' - 'A'] = true;

    int x = 0, y = 0;

    for (char ch : key) {
        ch = toupper(ch);
        if (ch < 'A' || ch > 'Z' || used[ch - 'A']) continue;

        matrix[x][y] = ch;
        pos[ch - 'A'][0] = x;
        pos[ch - 'A'][1] = y;
        used[ch - 'A'] = true;

        y++;
        if (y == 5) { y = 0; x++; }
    }

    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (!used[ch - 'A']) {
            matrix[x][y] = ch;
            pos[ch - 'A'][0] = x;
            pos[ch - 'A'][1] = y;
            used[ch - 'A'] = true;

            y++;
            if (y == 5) { y = 0; x++; }
        }
    }
}

void playfairEncryptPair(char a, char b, char &r1, char &r2) {
    int ax = pos[a - 'A'][0], ay = pos[a - 'A'][1];
    int bx = pos[b - 'A'][0], by = pos[b - 'A'][1];

    if (ax == bx) {
        r1 = matrix[ax][(ay + 1) % 5];
        r2 = matrix[bx][(by + 1) % 5];
    }
    else if (ay == by) {
        r1 = matrix[(ax + 1) % 5][ay];
        r2 = matrix[(bx + 1) % 5][by];
    }
    else {
        r1 = matrix[ax][by];
        r2 = matrix[bx][ay];
    }
}

string prepareText(string text) {
    string out = "";
    for (int i = 0; i < text.size(); i++) {
        char a = toupper(text[i]);
        if (a == 'J') a = 'I';
        if (!isalpha(a)) continue;

        char b = 'X';
        if (i + 1 < text.size()) {
            b = toupper(text[i + 1]);
            if (b == 'J') b = 'I';

            if (!isalpha(b) || a == b) {
                b = 'X';
            } else {
                i++;
            }
        }

        out += a;
        out += b;
    }
    return out;
}

void playfairEncrypt(string text) {
    string prepared = prepareText(text);
    string result = "";

    for (int i = 0; i < prepared.length(); i += 2) {
        char r1, r2;
        playfairEncryptPair(prepared[i], prepared[i + 1], r1, r2);
        result += r1;
        result += r2;
    }

    cout << "Encrypted: " << result << endl;
}

// ================= MAIN =================
int main() {
    int choice;
    string text, key;

    while (true) {
        cout << "\n1. Caesar Encrypt\n2. Caesar Decrypt\n3. Playfair Encrypt\n4. Exit\nEnter your choice: ";
        cin >> choice;
        cin.ignore(); // clear buffer

        switch (choice) {
            case 1:
                cout << "Enter text: ";
                getline(cin, text);
                caesarEncrypt(text, 3);
                cout << "Encrypted: " << text << endl;
                break;

            case 2:
                cout << "Enter text: ";
                getline(cin, text);
                caesarDecrypt(text, 3);
                cout << "Decrypted: " << text << endl;
                break;

            case 3:
                cout << "Enter key: ";
                getline(cin, key);
                generateKeyMatrix(key);

                cout << "Enter text: ";
                getline(cin, text);
                playfairEncrypt(text);
                break;

            case 4:
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
