#include <iostream>
#include <string>
using namespace std;

// XOR two binary strings
string xorStrings(string a, string b) {
    string result = "";
    for (int i = 1; i < b.length(); i++) {
        result += (a[i] == b[i]) ? '0' : '1';
    }
    return result;
}

// Perform CRC division (mod-2 division)
string crcDivide(string dividend, string divisor) {
    int pick = divisor.length();
    string temp = dividend.substr(0, pick);

    while (pick < dividend.length()) {
        if (temp[0] == '1')
            temp = xorStrings(temp, divisor) + dividend[pick];
        else
            temp = xorStrings(temp, string(pick, '0')) + dividend[pick];
        pick++;
    }

    // Last XOR
    if (temp[0] == '1')
        temp = xorStrings(temp, divisor);
    else
        temp = xorStrings(temp, string(divisor.length(), '0'));

    return temp;
}

// Generate CRC checksum
string generateCRC(string data, string poly) {
    int n = poly.length() - 1;
    string paddedData = data + string(n, '0'); // Append n zeros
    cout << "Modified data is : " << paddedData << endl;

    string remainder = crcDivide(paddedData, poly);
    string checksum = remainder.substr(remainder.length() - n);
    cout << "Checksum is : " << checksum << endl;

    return data + checksum; // Final codeword
}

// Verify CRC (detect errors)
bool verifyCRC(string received, string poly) {
    string remainder = crcDivide(received, poly);
    for (char c : remainder)
        if (c == '1') return false; // Error detected
    return true;
}

int main() {
    string data, poly;

    cout << "Enter data : ";
    cin >> data;
    cout << "Generating polynomial : ";
    cin >> poly;

    // Sender side
    string codeword = generateCRC(data, poly);
    cout << "Final code word is : " << codeword << endl;

    // Error detection test
    int choice;
    cout << "Test error detection 0(yes) 1(no)? : ";
    cin >> choice;

    if (choice == 0) {
        int pos;
        cout << "Enter the position where error is to be inserted: ";
        cin >> pos;

        // Flip bit at given position
        string erroneous = codeword;
        erroneous[pos] = (erroneous[pos] == '0') ? '1' : '0';
        cout << "Erroneous data: " << erroneous << endl;

        if (!verifyCRC(erroneous, poly))
            cout << "Error detected" << endl;
        else
            cout << "No error detected" << endl;
    } else {
        if (verifyCRC(codeword, poly))
            cout << "No error in transmission" << endl;
    }

    return 0;
}