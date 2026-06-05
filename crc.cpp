/*
To run the crc.cpp file, you can use the following command in your terminal:
g++ crc.cpp -o crc && ./crc
*/

#include <iostream>
#include <bits/stdc++.h>

using namespace std;

// Function to generate a random binary string of given length
string gen_string(int len) {
    string result; srand(time(0));
    for (int i = 0; i < len; i++) {
        result += (rand() % 2) ? '1' : '0';
    }
    return result;
}

// Function to perform modulo-2 division
string get_remainder(string dividend, const string &divisor) {
    int n = dividend.size(), m = divisor.size();
    string temp = dividend;

    for (int i = 0; i <= n - m; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < m; j++) {
                temp[i + j] = (temp[i + j] == divisor[j] ? '0' : '1');
            }
        }
    }
    return temp.substr(n - m + 1);
}

// Function to generate CRC code for given data and polynomial
string crc_gen(const string &data, const string &poly) {
    int r = poly.size() - 1;
    string padded = data + string(r, '0');
    string rem = get_remainder(padded, poly);
    return data + rem;
}

/* 
This function introduces random errors in the frame
by randomly flipping the bits at each position. You 
can adjust the error probability with value 'prob'.
*/
string error_gen(string frame) {
    int prob = 10; // probability of error = 1/prob
    for(auto &x : frame){
        if(rand() % prob == 0) x = (x == '1') ? '0' : '1';
    }
    return frame;
}

// Function to check if the received frame is correct using CRC
bool check_crc(const string &recv, const string &poly) {
    string rem = get_remainder(recv, poly);
    return all_of(rem.begin(), rem.end(), [](char c){ return c == '0'; });
}

int main() {
    int data_length = 10; // Length of the random data
    string poly = "110101"; // Example polynomial (x^5 + x^4 + x^2 + 1)
    string data = gen_string(data_length); // Random data generation

    // Generate the CRC code for the data with respect to the polynomial
    string frame = crc_gen(data, poly);
    cout << "Transmitted frame: " << frame << endl;

    // Corrupt the frame by introducing errors
    string corrupted = error_gen(frame);
    cout << "Received frame:    " << corrupted << endl;

    // Check if the received frame is correct
    if (check_crc(corrupted, poly)) cout << "Frame ACCEPTED\n";
    else cout << "Frame DISCARDED\n";

    return 0;
}