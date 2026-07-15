# How Huffman Coding Works

A beginner-friendly explanation of the algorithm behind this project.

---

## The Problem

Computers store text as bytes — each character takes **8 bits** (1 byte). The letter 'e' and the letter 'z' both use 8 bits, even though 'e' appears **far more often** in English text.

Wouldn't it be smarter to use **fewer bits** for common characters and **more bits** for rare ones?

That's exactly what Huffman Coding does.

---

## The Algorithm (Step by Step)

### Step 1: Count Frequencies

Read the entire file and count how many times each character appears.

```
Example input: "abracadabra"

Frequencies:
  'a' → 5
  'b' → 2
  'r' → 2
  'c' → 1
  'd' → 1
```

### Step 2: Build a Min-Heap (Priority Queue)

Put all characters into a **priority queue** (min-heap), sorted by frequency. The character with the **lowest frequency** is always at the top.

```
Min-Heap:
  [c:1] [d:1] [b:2] [r:2] [a:5]
```

### Step 3: Build the Huffman Tree (Greedy!)

This is the key step, and it uses a **greedy strategy**:

1. Pull out the **two smallest** nodes from the heap
2. Create a **new parent** node with their combined frequency
3. Push the parent back into the heap
4. Repeat until only **one node** remains — that's the root!

```
Iteration 1: Merge c(1) and d(1) → [cd](2)
Iteration 2: Merge b(2) and [cd](2) → [bcd](4)
Iteration 3: Merge r(2) and [bcd](4) → [rbcd](6)
Iteration 4: Merge a(5) and [rbcd](6) → [ROOT](11)
```

### Step 4: Assign Binary Codes

Traverse the tree from root to each leaf:
- Going **LEFT** = append `0`
- Going **RIGHT** = append `1`

```
         [11]
        /    \
      a(5)  [6]
           /    \
         r(2)  [4]
              /    \
            b(2)  [2]
                 /    \
               c(1)  d(1)

Huffman Codes:
  'a' → 0        (1 bit — most frequent!)
  'r' → 10       (2 bits)
  'b' → 110      (3 bits)
  'c' → 1110     (4 bits)
  'd' → 1111     (4 bits — least frequent)
```

### Step 5: Encode

Replace each character with its code:

```
Original:  a  b  r  a  c  a  d  a  b  r  a
Encoded:   0  110  10  0  1110  0  1111  0  110  10  0

Binary: 011010011100111101101 00 (23 bits + padding)
```

### Step 6: Decode

To decompress, start at the root and follow the bits:
- `0` → go left
- `1` → go right
- When you reach a leaf → output that character, go back to root

---

## Why Does This Work?

This approach is **optimal** because:

1. **Greedy choice**: Merging the two smallest nodes first ensures that the rarest characters end up deepest in the tree (longest codes), while frequent characters stay near the top (shortest codes).

2. **Prefix property**: No code is a prefix of another code. For example, if 'a' = `0`, no other code starts with `0`. This means we can decode without any ambiguity!

3. **Mathematical proof**: Huffman's algorithm produces the optimal prefix-free code for a given set of character frequencies.

---

## Compression Ratio

How much space do we actually save?

```
Original "abracadabra":
  11 characters × 8 bits = 88 bits

Huffman encoded:
  5×1 + 2×2 + 2×3 + 1×4 + 1×4 = 23 bits

Compression ratio: 23/88 = ~26% of original size!
That's about 74% space saved!
```

> **Note**: In practice, we also need to store the frequency table (or the tree) in the compressed file so we can decompress later. This adds some overhead, especially for small files.

---

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| **Hash Map** (`unordered_map`) | Storing character frequencies in O(1) |
| **Priority Queue** (`priority_queue`) | Min-heap for greedy tree construction |
| **Binary Tree** | The Huffman tree itself |
| **String** | Storing binary code representations |

---

## Real-World Uses

Huffman Coding is used in many real-world applications:

- **ZIP** files (as part of DEFLATE algorithm)
- **GZIP** compression
- **JPEG** images (final encoding step)
- **MP3** audio
- **PKZIP**, **WinRAR**, and other archivers
- Network **data transmission** protocols

It's one of the most widely used compression algorithms in computing! 🎉
