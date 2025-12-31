#include "header.hpp"

int main()
{
    int n;
    cin >> n;

    /*vector<vector<int>> H(n, vector<int>(n, 0));
    vector<vector<int>> H_inv;
    vector<int> B(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> H[i][j];
        }
    }*/

    vector<vector<int>> A = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    vector<int> B = {2, 4, 3};
    vector<int> C = {-7, -7, -5};
    vector<int> res;

    multiply_matrix(A, B, res);
    subtract_vector(res, C);

    for (int i = 0; i < 3; i++)
        cout << res[i] << ' ';
    return 0;
}