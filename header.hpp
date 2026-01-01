#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

// the smallest prime that doesn't fit in 3 bytes
const int mod = 16777259;

void inverse_matrix(vector<vector<int>> A, vector<vector<int>> &A_inv);

void multiply_matrix(vector<vector<int>> &A, vector<int> &B, vector<int> &C);

void add_vector(vector<int> &A, vector<int> &B);

void subtract_vector(vector<int> &A, vector<int> &B);

bool linearly_independent(vector<int> &A, vector<int> &B);

void multiply_square_matrices(vector<vector<int>> &A, vector<vector<int>> &B, vector<vector<int>> &C);

bool read_block(ifstream &file, int n, int bytes, vector<int> &dest);

void write_block(ofstream &file, int n, int bytes, vector<int> block);

void write_last_block(ofstream &file, int n, int bytes, vector<int> block);