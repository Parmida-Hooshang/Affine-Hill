#include "header.hpp"

#define ENC_BYTES 3
#define DEC_BYTES 4

enum Option { Encryption,
              Decryption,
              Recovery };

void encrypt_block(vector<vector<int>> &H, vector<int> &plain, vector<int> B, vector<int> &cipher)
{
    multiply_matrix(H, plain, cipher);
    add_vector(cipher, B);
}

void decrypt_block(vector<vector<int>> H_inv, vector<int> cipher, vector<int> B, vector<int> &plain)
{
    subtract_vector(cipher, B);
    multiply_matrix(H_inv, cipher, plain);
}

void encryption(int n, string plain_path, string cipher_path)
{
    vector<vector<int>> H(n, vector<int>(n, 0));
    vector<vector<int>> H_inv;
    vector<int> B(n, 0);

    cout << "Every number you enter will be considered mod 16777259." << endl;
    cout << "You should enter the key. First, enter a " << n << '*' << n << " coefficient matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
            H[i][j] = ((H[i][j] % mod) + mod) % mod;
        }
    }

    inverse_matrix(H, H_inv);

    cout << "Now, enter the vector of size " << n << " :" << endl;
    for (int i = 0; i < n; i++) {
        cin >> B[i];
        B[i] = ((B[i] % mod) + mod) % mod;
    }

    // reading the plaintext and writing to cipher text
    ifstream plain(plain_path, ios::binary);
    ofstream cipher(cipher_path, ios::binary);

    vector<int> buffer, dec_buff;
    bool finished = 0;

    while (!finished) {
        finished = read_block(plain, n, ENC_BYTES, buffer);
        encrypt_block(H, buffer, B, dec_buff);
        buffer.clear();
        write_block(cipher, n, DEC_BYTES, dec_buff);
        dec_buff.clear();
    }

    plain.close();
    cipher.close();
}

void decryption(int n, string plain_path, string cipher_path)
{
    vector<vector<int>> H(n, vector<int>(n, 0));
    vector<vector<int>> H_inv;
    vector<int> B(n, 0);

    cout << "Every number you enter will be considered mod 16777259." << endl;
    cout << "You should enter the key. First, enter a " << n << '*' << n << " coefficient matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
            H[i][j] = ((H[i][j] % mod) + mod) % mod;
        }
    }

    inverse_matrix(H, H_inv);

    cout << "Now, enter the vector of size " << n << " :" << endl;
    for (int i = 0; i < n; i++) {
        cin >> B[i];
        B[i] = ((B[i] % mod) + mod) % mod;
    }

    // reading the plaintext and writing to cipher text
    ifstream plain(plain_path, ios::binary);
    ofstream cipher(cipher_path, ios::binary);

    vector<int> buffer, enc_buff;
    bool finished = 0;

    finished = read_block(plain, n, DEC_BYTES, buffer);
    while (!finished) {
        if (finished)
            break;

        decrypt_block(H_inv, buffer, B, enc_buff);

        buffer.clear();
        finished = read_block(plain, n, DEC_BYTES, buffer);
        if (!finished)
            write_block(cipher, n, ENC_BYTES, enc_buff);
        else
            write_last_block(cipher, n, ENC_BYTES, enc_buff);
        enc_buff.clear();
    }

    plain.close();
    cipher.close();
}

void recovery(int n, string plain_path, string cipher_path)
{
}

int main(int argc, char *argv[])
{
    if (argc < 4) {
        throw runtime_error("Run the program with the following parameters: n, plain_path, cipher_path. Note that n is the number of rows and columns of the coefficient matrix (e.g. 3 for a 3*3 matrix)");
    }

    int n;

    try {
        n = stoi(argv[1]);
    }
    catch (const exception &e) {
        throw runtime_error("The first parameter (matrix size) must be an integer.");
    }

    cout << "Choose operation:" << endl;
    cout << "Encryption --> 0" << endl;
    cout << "Decryption --> 1" << endl;
    cout << "Key Recovery (KP Cryptanalysis) --> 2" << endl;

    int op;
    cin >> op;

    switch (op) {
    case Encryption:
        encryption(n, argv[2], argv[3]);
        break;

    case Decryption:
        decryption(n, argv[2], argv[3]);
        break;

    case Recovery:
        recovery(n, argv[2], argv[3]);
        break;

    default:
        throw runtime_error("Operation must be 0, 1, or 2. Try again.");
    }

    return 0;
}