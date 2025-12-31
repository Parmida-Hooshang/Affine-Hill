#include <iostream>
#include <vector>

using namespace std;

// the smallest prime that doesn't fit in 3 bytes
const int mod = 16777259;

void inverse_matrix(vector<vector<int>> A, vector<vector<int>> &A_inv);

void multiply_matrix(vector<vector<int>> &A, vector<int> &B, vector<int> &C);

void add_vector(vector<int> &A, vector<int> &B);

void subtract_vector(vector<int> &A, vector<int> &B);