#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int N = 20;
const int Q = 10000;
const int HALF_Q = Q / 2;

int secret_key[N];

struct Ciphertext {
    int a[N];
    int b;
};

void generate_key() {
    for (int i = 0; i < N; i++) {
        secret_key[i] = rand() % 2;
    }
}

Ciphertext encrypt(int message) {
    Ciphertext ct;
    int dot_product = 0;
    for (int i = 0; i < N; i++) {
        ct.a[i] = rand() % Q;
        dot_product = (dot_product + ct.a[i] * secret_key[i]) % Q;
    }
    int error = (rand() % 10) + 1;
    ct.b = (dot_product + error + message * HALF_Q) % Q;
    return ct;
}

int decrypt(Ciphertext ct) {
    int dot_product = 0;
    for (int i = 0; i < N; i++) {
        dot_product = (dot_product + ct.a[i] * secret_key[i]) % Q;
    }
    int result = (ct.b - dot_product + Q) % Q;
    if (result > Q / 4 && result < (3 * Q) / 4) {
        return 1;
    } else {
        return 0;
    }
}

Ciphertext homo_add(Ciphertext c1, Ciphertext c2) {
    Ciphertext res;
    for (int i = 0; i < N; i++) {
        res.a[i] = (c1.a[i] + c2.a[i]) % Q;
    }
    res.b = (c1.b + c2.b) % Q;
    return res;
}

int main() {
    srand(time(0));
    generate_key();

    int m1, m2;
    cout << "Enter first bit (0 or 1): ";
    cin >> m1;
    cout << "Enter second bit (0 or 1): ";
    cin >> m2;

    Ciphertext ctx1 = encrypt(m1);
    Ciphertext ctx2 = encrypt(m2);

    cout << "Performing homomorphic addition..." << endl;
    Ciphertext result_ctx = homo_add(ctx1, ctx2);

    int final_res = decrypt(result_ctx);
    cout << "Decrypted sum result: " << final_res << endl;

    return 0;
}
