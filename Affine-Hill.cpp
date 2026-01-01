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
    cout << "You should enter the key. First, enter a(n) " << n << '*' << n << " coefficient matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
            H[i][j] = ((H[i][j] % mod) + mod) % mod;
        }
    }

    inverse_matrix(H, H_inv);

    cout << "Now, enter a bias vector of size " << n << " :" << endl;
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
    cout << "You should enter the key. First, enter a(n) " << n << '*' << n << " coefficient matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
            H[i][j] = ((H[i][j] % mod) + mod) % mod;
        }
    }

    inverse_matrix(H, H_inv);

    cout << "Now, enter a bias vector of size " << n << " :" << endl;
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
    vector<vector<int>> X_cols, Y_cols;
    vector<int> x, y, x0, y0, B;
    int cnt = 0;

    ifstream plain(plain_path, ios::binary);
    ifstream cipher(cipher_path, ios::binary);

    bool finished = 0, nope, all_zero;
    finished |= read_block(plain, n, ENC_BYTES, x0);
    finished |= read_block(cipher, n, DEC_BYTES, y0);

    while (!finished && cnt < n) {
        x.clear();
        y.clear();
        finished |= read_block(plain, n, ENC_BYTES, x);
        finished |= read_block(cipher, n, DEC_BYTES, y);

        subtract_vector(x, x0);
        subtract_vector(y, y0);

        all_zero = 1;
        for (int a : x) {
            if (a != 0) {
                all_zero = 0;
                break;
            }
        }
        if (all_zero)
            continue;

        all_zero = 1;
        for (int a : y) {
            if (a != 0) {
                all_zero = 0;
                break;
            }
        }
        if (all_zero)
            continue;

        nope = 0;
        for (int i = 0; i < (int)X_cols.size(); i++) {
            if (!linearly_independent(X_cols[i], x)) {
                nope = 1;
                break;
            }
        }
        if (nope)
            continue;

        X_cols.push_back(x);
        Y_cols.push_back(y);
        cnt++;
    }

    plain.close();
    cipher.close();

    if ((int)X_cols.size() < n)
        throw runtime_error("The key cannot be uniquely determined. Either the given files are too small or the blocks are linearly dependent.");

    vector<vector<int>> X(n, vector<int>(n, 0)), Y(n, vector<int>(n, 0)), X_inv, H;

    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            X[i][j] = X_cols[j][i];
            Y[i][j] = Y_cols[j][i];
        }
    }

    inverse_matrix(X, X_inv);

    multiply_square_matrices(Y, X_inv, H);

    add_vector(X_cols[0], x0);
    add_vector(Y_cols[0], y0);

    multiply_matrix(H, X_cols[0], x);
    subtract_vector(Y_cols[0], x);

    cout << "The " << n << '*' << n << " coefficient matrix is:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << H[i][j] << ' ';
        cout << '\n';
    }

    cout << "And the bias vector is:" << endl;
    for (int i = 0; i < n; i++)
        cout << Y_cols[0][i] << ' ';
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