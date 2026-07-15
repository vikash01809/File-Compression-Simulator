/*
 * huffman.h
 * ---------
 * Header file for the Huffman Coding compression/decompression engine.
 *
 * This defines the core data structures:
 *   - HuffmanNode: represents a node in the Huffman binary tree
 *   - Compare: custom comparator so our priority queue acts as a min-heap
 *   - HuffmanCoder: main class that ties everything together
 *
 * Author: [Your Name]
 * Date: July 2026
 */

#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <unordered_map>
#include <queue>
#include <vector>

// ============================================================
//  HuffmanNode — each node in our Huffman tree
// ============================================================
// Leaf nodes store a character and its frequency.
// Internal nodes have '\0' as data and hold the combined
// frequency of their children.

struct HuffmanNode {
    char data;           // the character (only meaningful for leaf nodes)
    int freq;            // frequency / weight of this node
    HuffmanNode* left;   // left child  (represents '0')
    HuffmanNode* right;  // right child (represents '1')

    // Constructor — makes it easy to create new nodes
    HuffmanNode(char data, int freq)
        : data(data), freq(freq), left(nullptr), right(nullptr) {}
};

// ============================================================
//  Compare — custom comparator for the priority queue
// ============================================================
// We need a MIN-heap (smallest frequency on top), but C++ STL's
// priority_queue is a MAX-heap by default. So we flip the comparison:
// return true when 'a' has GREATER frequency than 'b'.

struct Compare {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        // If frequencies are equal, compare by character value for
        // deterministic ordering (critical for matching trees during decompress)
        if (a->freq == b->freq) {
            return a->data > b->data;
        }
        return a->freq > b->freq;
    }
};

// ============================================================
//  HuffmanCoder — the main compression/decompression class
// ============================================================

class HuffmanCoder {
public:
    HuffmanCoder();
    ~HuffmanCoder();

    // Compress a text file and save the result as a binary .huf file
    void compress(const std::string& inputFile, const std::string& outputFile);

    // Decompress a .huf file back to the original text
    void decompress(const std::string& inputFile, const std::string& outputFile);

private:
    HuffmanNode* root;  // root of the Huffman tree

    // Maps each character to its Huffman binary code (e.g., 'a' -> "010")
    std::unordered_map<char, std::string> huffmanCodes;

    // Maps each character to how many times it appears in the text
    std::unordered_map<char, int> frequencyTable;

    // --- Helper functions ---

    // Count character frequencies in the input text
    void buildFrequencyTable(const std::string& text);

    // Build the Huffman tree using a priority queue (greedy algorithm)
    HuffmanNode* buildHuffmanTree();

    // Recursively traverse the tree to assign binary codes
    void generateCodes(HuffmanNode* node, const std::string& code);

    // Recursively free all nodes in the tree (prevent memory leaks)
    void freeTree(HuffmanNode* node);

    // Convert text to a string of '0's and '1's using the Huffman codes
    std::string encode(const std::string& text);

    // Walk the Huffman tree bit-by-bit to recover the original text
    std::string decode(const std::string& encodedBits, int totalChars);

    // Rebuild the Huffman tree from stored code strings (for decompression)
    HuffmanNode* buildTreeFromCodes(const std::unordered_map<char, std::string>& codes);
};

#endif // HUFFMAN_H
