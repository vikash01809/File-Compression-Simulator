# 📦 File Compression Simulator

A C++ implementation of **Huffman Coding** for compressing and decompressing text files — built using binary trees, priority queues, and greedy algorithms.

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue?style=flat-square&logo=cplusplus)
![Algorithm](https://img.shields.io/badge/Algorithm-Huffman%20Coding-green?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)

---

## 📋 About

This project implements a **lossless file compression tool** using the Huffman Coding algorithm. It reads a text file, analyzes character frequencies, builds an optimal binary tree, and produces a compressed `.huf` file that takes up less space. The compressed file can then be fully decompressed back to its original content — no data is lost.

This project was built to demonstrate practical understanding of:
- **Trees** (Binary tree construction and traversal)
- **Priority Queues** (Min-heap using STL)
- **Greedy Algorithms** (Huffman's optimal merging strategy)
- **C++ STL** (unordered_map, priority_queue, vector, fstream)
- **Bitwise Operations** (packing/unpacking binary data)

---

## ✨ Features

- 🗜️ **Compress** any text file into a compact binary `.huf` format
- 📂 **Decompress** `.huf` files back to the original text (lossless)
- 📊 **Compression statistics** — see original vs compressed size and savings percentage
- 📋 **Huffman code table** — view the binary codes assigned to each character
- 📖 **Built-in algorithm explanation** — learn how Huffman Coding works from within the app
- ✅ **Input validation** and user-friendly error messages
- 🧹 **Memory management** — proper cleanup of dynamically allocated tree nodes

---

## 🛠️ Tech Stack

| Component | Technology |
|---|---|
| Language | C++17 |
| Data Structures | Binary Tree, Min-Heap (Priority Queue), Hash Map |
| Algorithm | Huffman Coding (Greedy) |
| Build System | Makefile / g++ |
| Standard Library | `<queue>`, `<unordered_map>`, `<fstream>`, `<vector>` |

---

## 🚀 Getting Started

### Prerequisites

- **g++** compiler with C++17 support
- **Make** (optional, for using the Makefile)
- A terminal / command prompt

### Build

**Using Make:**
```bash
make
```

**Manual compilation:**
```bash
g++ -std=c++17 -Wall -O2 -o compressor src/main.cpp src/huffman.cpp
```

### Run

```bash
./compressor          # Linux / macOS
compressor.exe        # Windows
```

---

## 📖 Usage

When you run the program, you'll see an interactive menu:

```
  ========================================
       FILE COMPRESSION SIMULATOR        
     Using Huffman Coding Algorithm       
  ========================================

  ----------------------------------------
  1. Compress a file
  2. Decompress a file
  3. About Huffman Coding
  4. Exit
  ----------------------------------------
  Enter your choice (1-4): 
```

### Compressing a File

1. Select option `1`
2. Enter the path to your text file (e.g., `sample/sample.txt`)
3. The program will display the Huffman codes and compression statistics
4. A compressed `.huf` file is created

### Decompressing a File

1. Select option `2`
2. Enter the path to the `.huf` file (e.g., `sample/sample.txt.huf`)
3. Enter a name for the output file (e.g., `recovered.txt`)
4. The original text is recovered!

### Example Output

```
  Compressing... please wait.

  +-------+------------------+
  | Char  | Huffman Code     |
  +-------+------------------+
  |   e   | 100              |
  |  SP   | 111              |
  |   t   | 0110             |
  |   a   | 0100             |
  +-------+------------------+

  Compression Complete!
  ----------------------------------------
  Original size    : 1024 bytes
  Compressed size  : 592 bytes
  Compression ratio: 42.2%
  Output saved to  : sample.txt.huf
  ----------------------------------------
```

---

## 📁 Project Structure

```
File-Compression-Simulator/
├── README.md              ← You are here!
├── .gitignore             ← Git ignore rules
├── Makefile               ← Build automation
├── src/
│   ├── main.cpp           ← Menu-driven CLI driver
│   ├── huffman.h          ← Class & struct declarations
│   └── huffman.cpp        ← Compression/decompression logic
├── sample/
│   └── sample.txt         ← Sample text file for testing
└── docs/
    └── how_it_works.md    ← Detailed algorithm explanation
```

---

## 🧠 How Huffman Coding Works

> For a detailed, beginner-friendly explanation with examples and diagrams, see [docs/how_it_works.md](docs/how_it_works.md).

**Quick summary:**

1. **Count** how often each character appears
2. **Build** a min-heap priority queue with all characters
3. **Merge** the two smallest nodes repeatedly (greedy!) to build a binary tree
4. **Traverse** the tree to assign binary codes (left = `0`, right = `1`)
5. **Encode** the file using these variable-length codes
6. **Decode** by walking the tree bit-by-bit

Characters that appear more often get shorter codes → overall file size shrinks!

---

## 🔧 Compressed File Format (`.huf`)

```
┌──────────────────────────────────────────┐
│ Header                                    │
│   ├─ 4 bytes: number of unique characters │
│   └─ For each character:                  │
│       ├─ 1 byte: the character            │
│       └─ 4 bytes: its frequency           │
├──────────────────────────────────────────┤
│ Data                                      │
│   ├─ 1 byte: padding bit count            │
│   └─ N bytes: Huffman-encoded bits        │
└──────────────────────────────────────────┘
```

---

## 📝 Skills Demonstrated

- **C++**: Classes, file I/O, bitwise operations, memory management, STL
- **Trees**: Building and traversing a binary tree (Huffman Tree)
- **Priority Queue**: Using `std::priority_queue` with a custom comparator as a min-heap
- **STL**: `unordered_map`, `priority_queue`, `vector`, `string`, `fstream`
- **Greedy Algorithms**: Huffman's algorithm always merges the two least-frequent nodes — a locally optimal choice that leads to a globally optimal solution

---

## 🤝 Contributing

Feel free to fork this repository and submit pull requests! Some ideas for improvements:
- Add support for binary file compression
- Implement adaptive Huffman coding
- Build a GUI using Qt or Dear ImGui
- Add unit tests

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

---

## 👤 Author

**[Your Name]**

- GitHub: [@yourusername](https://github.com/yourusername)

---

*Built with ❤️ as a data structures and algorithms project.*
