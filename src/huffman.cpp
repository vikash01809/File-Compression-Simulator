/*
 * huffman.cpp
 * -----------
 * Implementation of the HuffmanCoder class.
 *
 * This file contains the heart of the compression engine:
 *   - Building frequency tables
 *   - Constructing the Huffman tree (greedy algorithm + priority queue)
 *   - Generating variable-length binary codes
 *   - Compressing text into a binary file
 *   - Decompressing it back to the original text
 *
 * Compressed File Format (.huf):
 *   [Header]
 *     - 4 bytes: number of unique characters
 *     - For each unique char: 1 byte (char) + 4 bytes (code length) + N bytes (code string)
 *     - 4 bytes: total number of characters in the original file
 *   [Data]
 *     - 1 byte: number of padding bits added to the last byte
 *     - N bytes: the Huffman-encoded data, packed into bytes
 *
 * Author: [Your Name]
 * Date: July 2026
 */

#include "huffman.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

// ============================================================
//  Constructor & Destructor
// ============================================================

HuffmanCoder::HuffmanCoder() : root(nullptr) {
    // Nothing else to initialize — maps start empty by default
}

HuffmanCoder::~HuffmanCoder() {
    // Clean up the tree to prevent memory leaks
    freeTree(root);
}

// Recursively delete all nodes in the Huffman tree
void HuffmanCoder::freeTree(HuffmanNode* node) {
    if (node == nullptr) return;

    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// ============================================================
//  Step 1: Build the Frequency Table
// ============================================================
// Simply count how many times each character appears in the text.
// We store this in an unordered_map for O(1) average lookups.

void HuffmanCoder::buildFrequencyTable(const string& text) {
    frequencyTable.clear();

    for (char ch : text) {
        frequencyTable[ch]++;
    }
}

// ============================================================
//  Step 2: Build the Huffman Tree (Greedy Algorithm)
// ============================================================
// This is where the magic happens!
//
// We use a min-heap (priority queue) to always grab the two
// nodes with the SMALLEST frequency. We merge them into a new
// parent node and push it back. We keep doing this until only
// one node remains — that's our root.
//
// Why is this greedy? Because at each step, we're making the
// locally optimal choice (merge the smallest two), and it turns
// out this leads to a globally optimal solution.

HuffmanNode* HuffmanCoder::buildHuffmanTree() {
    // Create the min-heap using our custom Compare functor
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> minHeap;

    // Create a leaf node for each character and push it into the heap
    for (auto& pair : frequencyTable) {
        minHeap.push(new HuffmanNode(pair.first, pair.second));
    }

    // Edge case: if there's only one unique character in the file
    // We still need a proper tree structure, so we add a dummy parent
    if (minHeap.size() == 1) {
        HuffmanNode* onlyNode = minHeap.top();
        minHeap.pop();

        HuffmanNode* dummyRoot = new HuffmanNode('\0', onlyNode->freq);
        dummyRoot->left = onlyNode;
        return dummyRoot;
    }

    // Main loop: keep merging until we have a single tree
    while (minHeap.size() > 1) {
        // Pop the two smallest nodes
        HuffmanNode* left = minHeap.top();
        minHeap.pop();

        HuffmanNode* right = minHeap.top();
        minHeap.pop();

        // Create a new internal node with their combined frequency
        // Internal nodes don't represent any character, so we use '\0'
        HuffmanNode* parent = new HuffmanNode('\0', left->freq + right->freq);
        parent->left = left;
        parent->right = right;

        // Push the merged node back into the heap
        minHeap.push(parent);
    }

    // The last remaining node is the root of our Huffman tree
    return minHeap.top();
}

// ============================================================
//  Step 3: Generate Huffman Codes
// ============================================================
// We traverse the tree from root to each leaf.
// Every time we go LEFT, we append '0'.
// Every time we go RIGHT, we append '1'.
// When we reach a leaf, the accumulated string is that
// character's Huffman code.

void HuffmanCoder::generateCodes(HuffmanNode* node, const string& code) {
    if (node == nullptr) return;

    // Leaf node — we've found a character!
    if (!node->left && !node->right) {
        huffmanCodes[node->data] = code;
        return;
    }

    // Go left (append '0') and right (append '1')
    generateCodes(node->left, code + "0");
    generateCodes(node->right, code + "1");
}

// ============================================================
//  Encode — convert text to binary string using Huffman codes
// ============================================================

string HuffmanCoder::encode(const string& text) {
    string encoded = "";
    for (char ch : text) {
        encoded += huffmanCodes[ch];
    }
    return encoded;
}

// ============================================================
//  Decode — walk the tree bit-by-bit to recover text
// ============================================================
// Start at the root. For each bit:
//   '0' → go left
//   '1' → go right
// When we hit a leaf, output that character and go back to root.

string HuffmanCoder::decode(const string& encodedBits, int totalChars) {
    string decoded = "";
    decoded.reserve(totalChars);
    HuffmanNode* current = root;
    int charCount = 0;

    for (char bit : encodedBits) {
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        // Reached a leaf — found a character!
        if (!current->left && !current->right) {
            decoded += current->data;
            charCount++;
            if (charCount == totalChars) break;  // stop once we've decoded all original chars
            current = root;  // reset to the top for the next character
        }
    }

    return decoded;
}

// ============================================================
//  Rebuild Tree from Codes (for decompression)
// ============================================================
// Instead of rebuilding from frequencies (which can produce a
// different tree due to tie-breaking), we directly reconstruct
// the tree from the stored code strings.
// For each code: walk the tree creating nodes as needed,
// and place the character at the leaf.

HuffmanNode* HuffmanCoder::buildTreeFromCodes(const unordered_map<char, string>& codes) {
    HuffmanNode* treeRoot = new HuffmanNode('\0', 0);

    for (auto& pair : codes) {
        char ch = pair.first;
        const string& code = pair.second;
        HuffmanNode* current = treeRoot;

        for (size_t i = 0; i < code.size(); i++) {
            if (code[i] == '0') {
                // Go left — create the node if it doesn't exist
                if (!current->left) {
                    current->left = new HuffmanNode('\0', 0);
                }
                current = current->left;
            } else {
                // Go right — create the node if it doesn't exist
                if (!current->right) {
                    current->right = new HuffmanNode('\0', 0);
                }
                current = current->right;
            }
        }

        // We've reached the leaf — store the character
        current->data = ch;
    }

    return treeRoot;
}

//  COMPRESS — the main compression workflow
// ============================================================

void HuffmanCoder::compress(const string& inputFile, const string& outputFile) {

    // --- Read the entire input file into a string ---
    ifstream inFile(inputFile, ios::binary);
    if (!inFile.is_open()) {
        cout << "\n  [ERROR] Could not open file: " << inputFile << endl;
        cout << "  Make sure the file exists and the path is correct.\n" << endl;
        return;
    }

    stringstream buffer;
    buffer << inFile.rdbuf();
    string text = buffer.str();
    inFile.close();

    if (text.empty()) {
        cout << "\n  [ERROR] The file is empty. Nothing to compress.\n" << endl;
        return;
    }

    // --- Step 1: Count character frequencies ---
    buildFrequencyTable(text);

    // --- Step 2: Build the Huffman tree ---
    freeTree(root);       // clean up any tree from a previous run
    root = nullptr;
    root = buildHuffmanTree();

    // --- Step 3: Generate binary codes for each character ---
    huffmanCodes.clear();
    generateCodes(root, "");

    // Display the generated codes (educational / debugging purpose)
    cout << "\n  +-------+------------------+" << endl;
    cout << "  | Char  | Huffman Code     |" << endl;
    cout << "  +-------+------------------+" << endl;

    for (auto& pair : huffmanCodes) {
        string charDisplay;
        if (pair.first == '\n')      charDisplay = "\\n";
        else if (pair.first == '\r') charDisplay = "\\r";
        else if (pair.first == '\t') charDisplay = "\\t";
        else if (pair.first == ' ')  charDisplay = "SP";
        else                         charDisplay = string(1, pair.first);

        cout << "  | " << setw(4) << charDisplay << "  | "
             << setw(16) << left << pair.second << " |" << endl;
    }
    cout << "  +-------+------------------+" << endl;

    // --- Step 4: Encode the text ---
    string encodedBits = encode(text);

    // --- Step 5: Write everything to the compressed file ---
    ofstream outFile(outputFile, ios::binary);
    if (!outFile.is_open()) {
        cout << "\n  [ERROR] Could not create output file: " << outputFile << endl;
        return;
    }

    // Write header: number of unique characters
    int uniqueChars = huffmanCodes.size();
    outFile.write(reinterpret_cast<char*>(&uniqueChars), sizeof(int));

    // Write header: each (character, code_length, code_string)
    // Storing codes directly ensures decompression always rebuilds
    // the exact same tree, regardless of platform or STL implementation
    for (auto& pair : huffmanCodes) {
        char ch = pair.first;
        int codeLen = pair.second.size();
        outFile.write(&ch, sizeof(char));
        outFile.write(reinterpret_cast<char*>(&codeLen), sizeof(int));
        outFile.write(pair.second.c_str(), codeLen);
    }

    // Write the total number of characters in the original file
    // (needed so the decoder knows exactly when to stop)
    int totalChars = text.size();
    outFile.write(reinterpret_cast<char*>(&totalChars), sizeof(int));

    // Calculate how many padding bits we need to fill the last byte
    int totalBits = encodedBits.size();
    int paddingBits = (8 - (totalBits % 8)) % 8;

    // Write the padding count (1 byte)
    unsigned char padding = static_cast<unsigned char>(paddingBits);
    outFile.write(reinterpret_cast<char*>(&padding), 1);

    // Add padding zeros to the end of the bit string
    for (int i = 0; i < paddingBits; i++) {
        encodedBits += '0';
    }

    // Pack every 8 bits into a byte and write to file
    for (size_t i = 0; i < encodedBits.size(); i += 8) {
        unsigned char byte = 0;
        for (int j = 0; j < 8; j++) {
            byte = (byte << 1) | (encodedBits[i + j] - '0');
        }
        outFile.write(reinterpret_cast<char*>(&byte), 1);
    }

    outFile.close();

    // --- Show compression statistics ---
    long originalSize = text.size();

    // Calculate actual compressed file size
    long compressedSize = sizeof(int);  // uniqueChars count
    for (auto& pair : huffmanCodes) {
        compressedSize += sizeof(char) + sizeof(int) + pair.second.size();  // char + codeLen + code
    }
    compressedSize += sizeof(int);  // totalChars
    compressedSize += 1;            // padding byte
    compressedSize += (totalBits + paddingBits) / 8;  // encoded data bytes

    double ratio = (1.0 - (double)compressedSize / originalSize) * 100.0;

    cout << "\n  Compression Complete!" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  Original size    : " << originalSize << " bytes" << endl;
    cout << "  Compressed size  : " << compressedSize << " bytes" << endl;
    cout << "  Compression ratio: " << fixed << setprecision(1) << ratio << "%" << endl;
    cout << "  Output saved to  : " << outputFile << endl;
    cout << "  ----------------------------------------\n" << endl;
}

// ============================================================
//  DECOMPRESS — reverse the compression process
// ============================================================

void HuffmanCoder::decompress(const string& inputFile, const string& outputFile) {

    // --- Open the compressed file ---
    ifstream inFile(inputFile, ios::binary);
    if (!inFile.is_open()) {
        cout << "\n  [ERROR] Could not open file: " << inputFile << endl;
        cout << "  Make sure the .huf file exists and the path is correct.\n" << endl;
        return;
    }

    // --- Read the header ---
    // Number of unique characters
    int uniqueChars;
    inFile.read(reinterpret_cast<char*>(&uniqueChars), sizeof(int));

    if (uniqueChars <= 0) {
        cout << "\n  [ERROR] Invalid or corrupted compressed file.\n" << endl;
        inFile.close();
        return;
    }

    // Read the Huffman codes for each character
    huffmanCodes.clear();
    for (int i = 0; i < uniqueChars; i++) {
        char ch;
        int codeLen;
        inFile.read(&ch, sizeof(char));
        inFile.read(reinterpret_cast<char*>(&codeLen), sizeof(int));

        // Read the code string
        string code(codeLen, '\0');
        inFile.read(&code[0], codeLen);
        huffmanCodes[ch] = code;
    }

    // Read total character count
    int totalChars;
    inFile.read(reinterpret_cast<char*>(&totalChars), sizeof(int));

    // Read padding count
    unsigned char paddingBits;
    inFile.read(reinterpret_cast<char*>(&paddingBits), 1);

    // Read all remaining bytes (the actual encoded data)
    string encodedBits = "";
    unsigned char byte;
    while (inFile.read(reinterpret_cast<char*>(&byte), 1)) {
        // Convert each byte back to 8 binary characters
        for (int i = 7; i >= 0; i--) {
            encodedBits += ((byte >> i) & 1) ? '1' : '0';
        }
    }
    inFile.close();

    // Remove the padding bits we added during compression
    if (paddingBits > 0 && encodedBits.size() >= paddingBits) {
        encodedBits = encodedBits.substr(0, encodedBits.size() - paddingBits);
    }

    // --- Rebuild the Huffman tree from the stored codes ---
    // This is deterministic — no tie-breaking ambiguity!
    freeTree(root);
    root = nullptr;
    root = buildTreeFromCodes(huffmanCodes);

    // --- Decode the binary string back to text ---
    // Pass totalChars so the decoder stops at exactly the right point
    string decodedText = decode(encodedBits, totalChars);

    // --- Write the recovered text to the output file ---
    ofstream outFile(outputFile, ios::binary);
    if (!outFile.is_open()) {
        cout << "\n  [ERROR] Could not create output file: " << outputFile << endl;
        return;
    }
    outFile << decodedText;
    outFile.close();

    // --- Show results ---
    cout << "\n  Decompression Complete!" << endl;
    cout << "  ----------------------------------------" << endl;
    cout << "  Recovered text   : " << decodedText.size() << " bytes" << endl;
    cout << "  Output saved to  : " << outputFile << endl;
    cout << "  ----------------------------------------\n" << endl;
}
