#include <iostream>
using namespace std;

// Modular exponentiation: (base^exp) % mod
int modExp(int base, int exp, int mod) {
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

int main() {
    int p, g;
    int a, b, A, B, sharedKeyAlice, sharedKeyBob;

    // Step 1: Public values
    cout << "Enter a prime number p: ";
    cin >> p;

    cout << "Enter a primitive root modulo " << p << " (g): ";
    cin >> g;

    // Step 2: Alice
    cout << "Alice, enter your private key (a): ";
    cin >> a;
    A = modExp(g, a, p);
    cout << "Alice sends A = " << A << " to Bob.\n";

    // Step 3: Bob
    cout << "Bob, enter your private key (b): ";
    cin >> b;
    B = modExp(g, b, p);
    cout << "Bob sends B = " << B << " to Alice.\n";

    // Step 4: Shared key
    sharedKeyAlice = modExp(B, a, p);
    sharedKeyBob   = modExp(A, b, p);

    // Step 5: Output
    cout << "Shared secret computed by Alice: " << sharedKeyAlice << endl;
    cout << "Shared secret computed by Bob: " << sharedKeyBob << endl;

    if (sharedKeyAlice == sharedKeyBob)
        cout << "Success! Shared secret key is " << sharedKeyAlice << endl;
    else
        cout << "Error! Shared keys do not match.\n";

    return 0;
}
