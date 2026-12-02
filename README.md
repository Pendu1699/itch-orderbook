# itch-orderbook

A feed handler and limit order book for NASDAQ TotalView-ITCH 5.0, written in C++.

The goal is to take a full day of raw NASDAQ market data, decode every message, and rebuild the order book for every stock as fast as possible, then measure where the time actually goes. Later I want to move the parsing onto an FPGA and compare.

Work in progress. I'm learning C++ as I build this, so the commit history is pretty much a log of that.

## Status

- [x] Walk the file framing and count messages by type
- [ ] mmap the input instead of reading it all into RAM
- [ ] Decode message bodies (add, execute, cancel, delete, replace, trade)
- [ ] Order book per symbol (price-time priority)
- [ ] Run on a real trading day and benchmark properly (latency histograms, perf counters)
- [ ] FPGA version of the parser (SystemVerilog, Verilator + cocotb)

## Current numbers

5M synthetic messages, Apple M1, `-O2`: about **3.8 ns/msg** for framing and counting only. This doesn't decode anything yet, so it's a floor rather than a real result. Real-data numbers will go here once the decoder works.

## Build and run

Needs a C++20 compiler (tested with Apple clang 21).

```
clang++ -std=c++20 -O2 -Wall -Wextra -o build/itch_count src/main.cpp
```

There's a script that generates a fake ITCH file with realistic message lengths and type mix (bodies are zeroed):

```
python3 tools/make_sample.py data/sample.itch 5000000
./build/itch_count data/sample.itch
```

## Data

NASDAQ publishes sample ITCH 5.0 files for free at https://emi.nasdaq.com/ITCH/Nasdaq%20ITCH/. A day is roughly 3.5 to 6 GB gzipped and around 10 GB uncompressed. The format spec is [NQTVITCHspecification.pdf](https://www.nasdaqtrader.com/content/technicalsupport/specifications/dataproducts/NQTVITCHspecification.pdf).

The files use NASDAQ's BinaryFILE framing: each message is a 2-byte big-endian length followed by the message, whose first byte is the message type.

## License

MIT
