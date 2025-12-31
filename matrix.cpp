#include "header.hpp"

int modular_inverse(int n)
{
    return n <= 1 ? n : mod - (long long)(mod / n) * modular_inverse(mod % n) % mod;
}

void inverse_matrix(vector<vector<int>> A, vector<vector<int>> &A_inv)
{
    int n = (int)A.size();
    A_inv.clear();
    A_inv.assign(n, vector<int>(n));
    vector<vector<int>> res(n, vector<int>(n, 0));
    vector<int> perm(n, 0);

    for (int i = 0; i < n; i++) {
        res[i][i] = 1;
        perm[i] = i;
    }

    for (int c = 0; c < n; c++) {
        int best_row = -1;
        int best_val = 0;

        for (int r = c; r < n; r++) {
            int cur = (A[perm[r]][c] + mod) % mod;
            if (cur != 0) {
                if (best_row == -1 || cur > best_val) {
                    best_row = r;
                    best_val = cur;
                }
            }
        }

        if (best_row == -1) {
            throw runtime_error("The given matrix is not invertible.");
        }

        swap(perm[c], perm[best_row]);

        int pivot_inv = modular_inverse(A[perm[c]][c]);

        for (int j = 0; j < n; j++) {
            A[perm[c]][j] *= pivot_inv;
            A[perm[c]][j] %= mod;

            res[perm[c]][j] *= pivot_inv;
            res[perm[c]][j] %= mod;
        }

        for (int i = 0; i < n; i++) {
            if (i == perm[c])
                continue;

            int factor = A[i][c];
            if (factor == 0)
                continue;

            for (int j = 0; j < n; j++) {
                A[i][j] = (A[i][j] - factor * A[perm[c]][j]) % mod;
                A[i][j] = (A[i][j] + mod) % mod;

                res[i][j] = (res[i][j] - factor * res[perm[c]][j]) % mod;
                res[i][j] = (res[i][j] + mod) % mod;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A_inv[i][j] = res[perm[i]][j];
        }
    }
}

void multiply_matrix(vector<vector<int>> &A, vector<int> &B, vector<int> &C)
{
    int n = (int)A.size();
    C.clear();
    C.assign(n, 0);

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            C[r] += ((A[r][c] * B[c]) % mod + mod) % mod;
            C[r] %= mod;
        }
    }
}

void add_vector(vector<int> &A, vector<int> &B)
{
    int n = (int)A.size();
    for (int i = 0; i < n; i++)
        A[i] = ((A[i] + B[i]) % mod + mod) % mod;
}

void subtract_vector(vector<int> &A, vector<int> &B)
{
    int n = (int)A.size();
    for (int i = 0; i < n; i++)
        A[i] = ((A[i] - B[i]) % mod + mod) % mod;
}