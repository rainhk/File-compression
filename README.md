# File-compression
Project 2: lossless file compression using Huffman coding and LZ77 + Huffman.

Build with C++17:

```sh
g++ -std=c++17 *.cpp -o compressor
./compressor --test
./compressor
```

The interactive tool supports arbitrary binary files. Choose the same method when
compressing and decompressing. Huffman produces `.huffzip` files; hybrid produces
`.hybridzip` files. Decompression restores the original filename in the archive's
directory. The tool reports an error if the output path already exists.

Huffman encodes original bytes directly. Hybrid first runs LZ77, then applies one
Huffman table to the entire LZ77 byte stream. Decompression reverses these steps.

The Huffman data starts with a 2-byte symbol count and an 8-byte valid payload bit
count, both big-endian. Each table entry stores the symbol, its 1-byte code length,
and its code packed into bytes with zero padding. The packed payload follows.
Empty input has a ten-byte zero header; a single unique symbol gets code `0`.
FileIO separately appends the original filename and its 1-byte length. That trailer
is removed before Huffman decoding; the existing filename format supports up to
255 filename bytes.

Tests check exact byte equality for LZ77, Huffman and hybrid round trips, including
all eleven Canterbury Corpus files, binary data, padding, and reused objects.
Independent format fixtures and malformed Huffman inputs are also checked. Run
from the repository directory so the test files can be found.

The only LZ77 algorithm change resets its search-window position at the start of
encoding. Without this reset, reusing an object after a long input can skip valid
matches in the next input.

For n input bytes, k distinct symbols (at most 256), maximum code length L (at most
255), total table code lengths S, and B encoded payload bits, Huffman encoding takes
O(n + k^2 + S + B*L) time. Tree construction uses linear scans, and erasing
from the front of the bit buffer may shift O(L) characters per packed byte.
Decoding takes O(S + B) time. Auxiliary
space is O(k + S + L), excluding input and returned output; decoding stores up to
O(S) tree nodes. With the fixed 256-byte alphabet, L and S are bounded constants,
so encoding and decoding are linear in input/output size and auxiliary space is
constant. Returned compressed or decompressed data requires space proportional
to its size.
