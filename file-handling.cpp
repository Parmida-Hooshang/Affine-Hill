#include "header.hpp"

bool read_block(ifstream &file, int n, int bytes, vector<int> &dest)
{
    char buffer[bytes];
    unsigned long long int element;
    bool fin = 0;
    for (int i = 0; i < n; i++) {
        if (fin) {
            dest.push_back(0);
            continue;
        }

        element = 0;
        if (file.read(buffer, bytes)) {
            for (int k = 0; k < bytes; k++) {
                element <<= 8;
                element |= static_cast<unsigned char>(buffer[k]);
            }
            dest.push_back(element);
        }

        int rest = file.gcount();
        if (rest >= bytes)
            continue;

        for (int i = 0; i < rest; i++) {
            element <<= 8;
            element |= static_cast<unsigned char>(buffer[i]);
        }

        // padding
        element <<= 1;
        element |= 1;
        element <<= 7;

        for (int i = rest + 1; i < bytes; i++)
            element <<= 8;

        dest.push_back(element);
        fin = 1;
    }
    return fin;
}

void write_block(ofstream &file, int n, int bytes, vector<int> block)
{
    char buffer[bytes];
    unsigned char mask = -1;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < bytes; i++) {
            buffer[i] = ((unsigned long long)block[k] >> ((bytes - 1 - i) * 8)) & mask;
        }
        file.write(buffer, bytes);
    }
}

void write_last_block(ofstream &file, int n, int bytes, vector<int> block)
{
    char buffer[bytes], buffer2[bytes];
    unsigned char mask = -1;
    int indx, com = n;
    for (int i = n - 1; i >= 0; i--) {
        if (block[i] == 0) {
            com--;
            continue;
        }

        com--;
        for (int k = 0; k < bytes; k++) {
            buffer[k] = ((unsigned long long)block[i] >> ((bytes - 1 - k) * 8)) & mask;
        }

        indx = bytes - 1;
        while (buffer[indx] == 0) {
            indx--;
        }
        indx--;

        break;
    }

    for (int i = 0; i < com; i++) {
        for (int k = 0; k < bytes; k++) {
            buffer2[k] = ((unsigned long long)block[i] >> ((bytes - 1 - k) * 8)) & mask;
        }
        file.write(buffer2, bytes);
    }
    file.write(buffer, indx + 1);
}