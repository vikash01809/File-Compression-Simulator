/*
 * test_compress.cpp
 * -----------------
 * Quick automated test: compress sample.txt, then decompress,
 * then compare with the original.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "huffman.h"

using namespace std;

string readFile(const string& path) {
    ifstream f(path, ios::binary);
    if (!f.is_open()) return "";
    stringstream buf;
    buf << f.rdbuf();
    return buf.str();
}

int main() {
    HuffmanCoder coder;

    string inputFile = "sample/sample.txt";
    string compressedFile = "sample/sample.txt.huf";
    string decompressedFile = "sample/recovered.txt";

    cout << "=== Test 1: Compress ===" << endl;
    coder.compress(inputFile, compressedFile);

    cout << "=== Test 2: Decompress ===" << endl;
    coder.decompress(compressedFile, decompressedFile);

    cout << "=== Test 3: Verify ===" << endl;
    string original = readFile(inputFile);
    string recovered = readFile(decompressedFile);

    if (original == recovered) {
        cout << "\n  [PASS] Decompressed file matches the original! (" 
             << original.size() << " bytes)" << endl;
    } else {
        cout << "\n  [FAIL] Files do NOT match!" << endl;
        cout << "  Original size  : " << original.size() << " bytes" << endl;
        cout << "  Recovered size : " << recovered.size() << " bytes" << endl;
    }

    cout << "\n  All tests complete." << endl;
    return 0;
}
