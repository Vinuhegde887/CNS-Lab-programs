#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// Encrypt function
string encrypt(string text, string key) {
    string result = "";
    int keyLen = key.length();

    for (int i = 0, j = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            char keyChar = toupper(key[j % keyLen]) - 'A';
            char encrypted = ((toupper(text[i]) - 'A' + keyChar) % 26) + 'A';
            result += encrypted;
            j++;
        } else {
            result += text[i];
        }
    }
    return result;
}

// Decrypt function
string decrypt(string text, string key) {
    string result = "";
    int keyLen = key.length();

    for (int i = 0, j = 0; i < text.length(); i++) {
        if (isalpha(text[i])) {
            char keyChar = toupper(key[j % keyLen]) - 'A';
            char decrypted = ((toupper(text[i]) - 'A' - keyChar + 26) % 26) + 'A';
            result += decrypted;
            j++;
        } else {
            result += text[i];
        }
    }
    return result;
}

int main() {
    string text, key;
    int choice;

    while (true) {
        cout << "\nVigenere Cipher\n1. Encrypt\n2. Decrypt\n3. Exit\nEnter choice: ";
        cin >> choice;
        cin.ignore(); // clear buffer

        if (choice == 3) break;

        cout << "Enter text: ";
        getline(cin, text);

        cout << "Enter key: ";
        getline(cin, key);

        if (choice == 1) {
            cout << "Encrypted: " << encrypt(text, key) << endl;
        } else if (choice == 2) {
            cout << "Decrypted: " << decrypt(text, key) << endl;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
