/*
 * main.cpp
 * --------
 * Driver program for the File Compression Simulator.
 *
 * Provides a simple, menu-driven command-line interface that lets the user:
 *   1. Compress a text file using Huffman Coding
 *   2. Decompress a .huf file back to the original text
 *   3. Learn about how Huffman Coding works
 *   4. Exit the program
 *
 * Author: [Your Name]
 * Date: July 2026
 */

#include <iostream>
#include <string>
#include "huffman.h"

using namespace std;

// ============================================================
//  UI Helper Functions
// ============================================================

void showBanner() {
    cout << "\n";
    cout << "  ========================================" << endl;
    cout << "       FILE COMPRESSION SIMULATOR        " << endl;
    cout << "     Using Huffman Coding Algorithm       " << endl;
    cout << "  ========================================" << endl;
    cout << endl;
}

void showMenu() {
    cout << "  ----------------------------------------" << endl;
    cout << "  1. Compress a file" << endl;
    cout << "  2. Decompress a file" << endl;
    cout << "  3. About Huffman Coding" << endl;
    cout << "  4. Exit" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  Enter your choice (1-4): ";
}

void showAbout() {
    cout << "\n";
    cout << "  ========================================" << endl;
    cout << "       ABOUT HUFFMAN CODING" << endl;
    cout << "  ========================================" << endl;
    cout << endl;
    cout << "  Huffman Coding is a lossless data compression" << endl;
    cout << "  algorithm developed by David A. Huffman in 1952" << endl;
    cout << "  while he was a student at MIT." << endl;
    cout << endl;
    cout << "  HOW IT WORKS:" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  1. Read the file and count the frequency" << endl;
    cout << "     of each character." << endl;
    cout << endl;
    cout << "  2. Build a min-heap (priority queue) with" << endl;
    cout << "     all unique characters as leaf nodes." << endl;
    cout << endl;
    cout << "  3. Repeatedly extract the two nodes with" << endl;
    cout << "     the smallest frequency, merge them into" << endl;
    cout << "     a new parent node, and push it back." << endl;
    cout << "     (This is the GREEDY step!)" << endl;
    cout << endl;
    cout << "  4. Traverse the resulting binary tree:" << endl;
    cout << "     - Going LEFT  = append '0'" << endl;
    cout << "     - Going RIGHT = append '1'" << endl;
    cout << "     The path to each leaf gives that" << endl;
    cout << "     character's unique binary code." << endl;
    cout << endl;
    cout << "  5. Replace each character in the file with" << endl;
    cout << "     its Huffman code to produce compressed data." << endl;
    cout << endl;
    cout << "  KEY INSIGHT:" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  Characters that appear MORE often get" << endl;
    cout << "  SHORTER codes, and characters that appear" << endl;
    cout << "  LESS often get LONGER codes. This way," << endl;
    cout << "  the total number of bits is minimized!" << endl;
    cout << endl;
    cout << "  DATA STRUCTURES USED:" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  - Binary Tree    (Huffman Tree)" << endl;
    cout << "  - Priority Queue (Min-Heap via STL)" << endl;
    cout << "  - Hash Map       (Frequency Table)" << endl;
    cout << "  - Greedy Algorithm for optimal merging" << endl;
    cout << endl;
}

// ============================================================
//  Main — entry point
// ============================================================

int main() {
    HuffmanCoder coder;
    int choice;
    string inputFile, outputFile;

    showBanner();

    while (true) {
        showMenu();
        cin >> choice;

        // Handle invalid input (e.g., user types a letter instead of number)
        if (cin.fail()) {
            cin.clear();            // clear the error flag
            cin.ignore(10000, '\n'); // discard bad input
            cout << "\n  [!] Please enter a number between 1 and 4.\n" << endl;
            continue;
        }
        cin.ignore();  // clear the leftover newline character

        switch (choice) {
            case 1: {
                // --- Compress a file ---
                cout << "\n  Enter the path of the file to compress: ";
                getline(cin, inputFile);

                // Automatically name the output file by adding .huf extension
                outputFile = inputFile + ".huf";

                cout << "  Output will be saved as: " << outputFile << endl;
                cout << "\n  Compressing... please wait." << endl;

                coder.compress(inputFile, outputFile);
                break;
            }

            case 2: {
                // --- Decompress a file ---
                cout << "\n  Enter the path of the .huf file to decompress: ";
                getline(cin, inputFile);

                cout << "  Enter the output filename (e.g., recovered.txt): ";
                getline(cin, outputFile);

                cout << "\n  Decompressing... please wait." << endl;

                coder.decompress(inputFile, outputFile);
                break;
            }

            case 3: {
                // --- Show algorithm explanation ---
                showAbout();
                break;
            }

            case 4: {
                // --- Exit ---
                cout << "\n  Thank you for using File Compression Simulator!" << endl;
                cout << "  Goodbye! :)\n" << endl;
                return 0;
            }

            default: {
                cout << "\n  [!] Invalid choice. Please enter a number between 1 and 4.\n" << endl;
                break;
            }
        }
    }

    return 0;
}
