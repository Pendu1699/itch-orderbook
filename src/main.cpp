// itch-orderbook, step 1: walk a NASDAQ TotalView-ITCH 5.0 file and count
// messages by type.
//
// File layout (NASDAQ "BinaryFILE" framing):
//   [2-byte big-endian length][message of that many bytes]
//   [2-byte big-endian length][message ...]
//   ...
// The first byte of every message is its type: 'A' = add order,
// 'D' = delete order, 'E' = order executed, and so on.

#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>

// Load the whole file into one contiguous buffer.
// Design choice: simple, and parsing from memory is fast. The cost is RAM:
// a real ITCH day is ~10 GB. In step 2 we replace this with mmap.
static std::vector<std::uint8_t> read_file(const char* path) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);  // ate = start at end
    if (!in) {
        std::fprintf(stderr, "cannot open %s\n", path);
        std::exit(1);
    }
    const std::streamsize size = in.tellg();  // position at end == file size
    in.seekg(0);
    std::vector<std::uint8_t> buf(static_cast<std::size_t>(size));
    in.read(reinterpret_cast<char*>(buf.data()), size);
    return buf;
}

// Network data is big-endian (most significant byte first).
// Your M1 is little-endian, so we assemble the number by hand.
static inline std::uint16_t read_be16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>((p[0] << 8) | p[1]);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        std::fprintf(stderr, "usage: %s <itch-file>\n", argv[0]);
        return 1;
    }

    const std::vector<std::uint8_t> buf = read_file(argv[1]);

    // One counter per possible byte value, so the type byte is the index.
    // No map, no hashing: a single array lookup per message.
    std::array<std::uint64_t, 256> counts{};
    std::uint64_t total = 0;
    std::size_t pos = 0;

    const auto t0 = std::chrono::steady_clock::now();

    while (pos + 2 <= buf.size()) {
        const std::uint16_t len = read_be16(&buf[pos]);
        pos += 2;
        if (len == 0 || pos + len > buf.size()) {
            std::fprintf(stderr, "corrupt or truncated message at byte %zu\n", pos - 2);
            break;
        }
        const std::uint8_t type = buf[pos];
        ++counts[type];
        ++total;
        pos += len;  // skip the body; step 3 will decode it
    }

    const auto t1 = std::chrono::steady_clock::now();
    const double ns =
        static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count());

    for (int t = 0; t < 256; ++t) {
        if (counts[t] != 0) {
            std::printf("  '%c'  %12llu\n", t, static_cast<unsigned long long>(counts[t]));
        }
    }
    std::printf("total %llu messages in %.3f ms (%.2f ns/msg)\n",
                static_cast<unsigned long long>(total), ns / 1e6,
                total ? ns / static_cast<double>(total) : 0.0);
    return 0;
}
