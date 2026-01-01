#include "header.hpp"

int modular_inverse(int n)
{
    return n <= 1 ? n : mod - (long long)(mod / n) * modular_inverse(mod % n) % mod;
}

void inverse_matrix(vector<vector<int>> A, vector<vector<int>> &A_inv)
{
    int n = (int)A.size();
    A_inv.assign(n, vector<int>(n, 0));

    vector<vector<int>> aug(n, vector<int>(2 * n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i][j] = (A[i][j] % mod + mod) % mod;
        }
        aug[i][n + i] = 1;
    }

    for (int col = 0; col < n; col++) {
        int pivot_row = -1;
        for (int row = col; row < n; row++) {
            if (aug[row][col] != 0) {
                pivot_row = row;
                break;
            }
        }

        if (pivot_row == -1)
            throw runtime_error("The given matrix is not invertible.");

        swap(aug[col], aug[pivot_row]);

        int pivot_inv = modular_inverse(aug[col][col]);
        for (int j = 0; j < 2 * n; j++)
            aug[col][j] = (((long long)aug[col][j] * pivot_inv) % mod + mod) % mod;

        for (int row = 0; row < n; row++) {
            if (row == col)
                continue;

            int factor = aug[row][col];
            if (factor == 0)
                continue;

            for (int j = 0; j < 2 * n; j++) {
                aug[row][j] = (aug[row][j] - (((long long)factor * aug[col][j]) % mod) + mod) % mod;
                if (aug[row][j] < 0)
                    aug[row][j] += mod;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A_inv[i][j] = aug[i][n + j];
        }
    }
}

void multiply_matrix(vector<vector<int>> &A, vector<int> &B, vector<int> &C)
{
    int n = (int)A.size();

    C.clear();
    C.assign(n, 0);

    for (int r = 0; r < n; r++) {
        long long sum = 0;
        for (int c = 0; c < n; c++) {
            sum += (((long long)(A[r][c] % mod) * ((long long)B[c] % mod)) % mod + mod) % mod;
            sum %= mod;
        }
        C[r] = (sum % mod + mod) % mod;
    }
}

void add_vector(vector<int> &A, vector<int> &B)
{
    int n = (int)A.size();
    for (int i = 0; i < n; i++) {
        A[i] = ((((long long)A[i] % mod) + (B[i] % mod)) % mod + mod) % mod;
    }
}

void subtract_vector(vector<int> &A, vector<int> &B)
{
    int n = (int)A.size();
    for (int i = 0; i < n; i++) {
        A[i] = ((((long long)A[i] % mod) - (B[i] % mod)) % mod + mod) % mod;
    }
}

bool linearly_independent(vector<int> &A, vector<int> &B)
{
    bool A_zero = 1, B_zero = 1;
    for (int x : A) {
        if (x != 0) {
            A_zero = 0;
            break;
        }
    }

    for (int x : B) {
        if (x != 0) {
            B_zero = 0;
            break;
        }
    }

    if (A_zero || B_zero)
        return 0;

    int a = -1;
    for (int i = 0; i < (int)A.size(); i++) {
        if (A[i] != 0 && B[i] != 0) {
            a = modular_inverse(A[i]);
            a = ((long long int)a * B[i]) % mod;
            break;
        }
    }

    if (a == -1)
        return 1;

    for (int i = 0; i < (int)A.size(); i++) {
        if ((A[i] * (long long int)a) % mod != B[i])
            return 1;
    }

    return 0;
}

void multiply_square_matrices(vector<vector<int>> &A, vector<vector<int>> &B, vector<vector<int>> &C)
{
    int n = (int)A.size();

    C.clear();
    C.assign(n, vector<int>(n, 0));

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            long long sum = 0;
            for (int k = 0; k < n; k++) {
                sum += (((long long)(A[r][k] % mod) * ((long long)B[k][c] % mod)) % mod + mod) % mod;
                sum %= mod;
            }
            C[r][c] = (sum % mod + mod) % mod;
        }
    }
}