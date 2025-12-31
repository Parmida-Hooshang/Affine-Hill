#include "header.hpp"

int main()
{

    ifstream plain("test.txt", ios::binary);
    vector<int> buf;

    read_block(plain, 3, 3, buf);
    char c;
    int tmp;
    unsigned char mask = -1;
    for (int i = 0; i < 3; i++) {
        tmp = buf[i];
        for (int j = 0; j < 3; j++) {
            c = tmp & mask;
            tmp >>= 8;
            cout << c << ' ';
        }
    }
    plain.close();
    ofstream cipher("test.txt", ios::binary);

    write_last_block(cipher, 3, 3, buf);

    cipher.close();

    /*int n;
    cin >> n;

    vector<vector<int>> H(n, vector<int>(n, 0));
    vector<vector<int>> H_inv;
    vector<int> B(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
        }
    }

    inverse_matrix(H, H_inv);

    for (int i = 0; i < n; i++)
        cin >> B[i];
    */
    return 0;
}