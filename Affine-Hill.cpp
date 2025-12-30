#include "header.hpp"

int main()
{
    int n;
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
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << H_inv[i][j] << ' ';
        }
        cout << '\n';
    }
    return 0;
}