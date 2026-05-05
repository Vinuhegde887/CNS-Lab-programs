#include <iostream>
using namespace std;

// Function to compute GCD
int gcd(int a, int b) {
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

// Function to compute modular inverse (Extended Euclidean Algorithm)
int modInverse(int e, int phi) {
    int t = 0, new_t = 1;
    int r = phi, new_r = e;

    while (new_r != 0) {
        int quotient = r / new_r;

        int temp = new_t;
        new_t = t - quotient * new_t;
        t = temp;

        temp = new_r;
        new_r = r - quotient * new_r;
        r = temp;
    }

    if (r > 1) return -1; // Not invertible
    if (t < 0) t += phi;

    return t;
}

// Fast modular exponentiation
int modExp(int base, int exp, int mod) {
    int result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp /= 2;
        base = (base * base) % mod;
    }
    return result;
}

int main() {
    int p, q, n, phi, e, d, m, c;

    // Step 1: Input primes
    cout << "Enter two prime numbers p and q: ";
    cin >> p >> q;

    // Step 2: Compute n and phi
    n = p * q;
    phi = (p - 1) * (q - 1);

    // Step 3: Choose e
    cout << "Enter e such that 1 < e < " << phi 
         << " and gcd(e, " << phi << ") = 1: ";
    cin >> e;

    if (gcd(e, phi) != 1) {
        cout << "e and phi(n) are not coprime. Aborting.\n";
        return 1;
    }

    // Step 4: Compute d
    d = modInverse(e, phi);
    if (d == -1) {
        cout << "Modular inverse doesn't exist. Aborting.\n";
        return 1;
    }

    // Keys
    cout << "Public Key: (" << e << ", " << n << ")\n";
    cout << "Private Key: (" << d << ", " << n << ")\n";

    // Step 5: Encrypt
    cout << "Enter message (m < " << n << "): ";
    cin >> m;

    c = modExp(m, e, n);
    cout << "Encrypted message: " << c << endl;

    // Step 6: Decrypt
    int decrypted = modExp(c, d, n);
    cout << "Decrypted message: " << decrypted << endl;

    return 0;
}
