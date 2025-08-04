# eBPF-CompressLog

A Linux kernel module exposing `/dev/rlog` for high-throughput, zero-copy logging with on-the-fly eBPF-based compression.

## Features
- Character device interface (`open`, `read`, `write`, `ioctl`)
- Lock-less ring buffer for real-time data
- Optional eBPF tracepoint attachment
- Debugfs statistics
- Pure software, no external hardware

## Build & Run
```bash
make
sudo make install
echo "test" > /dev/rlog
cat /dev/rlog
sudo make remove
