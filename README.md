# C++ Performance Monitor

![C++](https://img.shields.io/badge/C++-11+-blue.svg) ![License](https://img.shields.io/badge/License-MIT-green.svg) ![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)

A lightweight, high-performance system resource monitoring tool written in C++. Real-time monitoring of CPU, memory, and process metrics with beautiful console visualization.

## Features

- **⚡ Lightning Fast**: Native C++ performance with minimal overhead
- **📊 Real-time Monitoring**: Live CPU and memory usage tracking
- **🎨 Visual Display**: Progress bars and formatted output
- **💾 Memory Tracking**: System and process-level memory monitoring
- **⏱️ Benchmarking**: Built-in function execution timing
- **🔧 Configurable**: Adjustable update intervals and iterations
- **🪶 Lightweight**: Minimal dependencies, small binary size

## Installation

### Build from Source

```bash
# Clone the repository
git clone https://github.com/x0VIER/cpp-performance-monitor.git
cd cpp-performance-monitor

# Build
make

# Run
./performance_monitor
```

### System-wide Installation

```bash
# Install to /usr/local/bin
sudo make install

# Run from anywhere
performance_monitor
```

## Usage

### Basic Monitoring

```bash
# Start monitoring with default settings (2-second interval)
./performance_monitor

# Custom update interval (5 seconds)
./performance_monitor -i 5

# Limited iterations (run 10 times)
./performance_monitor -n 10

# Combine options
./performance_monitor -i 1 -n 20
```

### Benchmark Mode

```bash
# Run performance benchmarks
./performance_monitor --benchmark
```

### Command Line Options

| Option | Description | Default |
|--------|-------------|---------|
| `-i, --interval N` | Update interval in seconds | 2 |
| `-n, --iterations N` | Number of iterations (0 = infinite) | 0 |
| `-b, --benchmark` | Run benchmark mode | - |
| `-h, --help` | Show help message | - |

## Output Example

```
══════════════════════════════════════════════════════════════════════
SYSTEM PERFORMANCE MONITOR
══════════════════════════════════════════════════════════════════════

🖥️  CPU Usage:     [████████████████████░░░░░░░░░░░░░░░░░░░░░░░░░░░░] 42.3%

💾 Memory Usage:  [████████████████████████████████░░░░░░░░░░░░░░░░░░] 65.8%
   Total:         15.63 GB
   Used:          10.28 GB
   Free:          5.35 GB

📊 Process Memory: 12.45 MB

⏱️  Monitor Uptime: 0h 5m 32s
══════════════════════════════════════════════════════════════════════
```

## API Usage

### In Your C++ Project

```cpp
#include "performance_monitor.cpp"

int main() {
    PerformanceMonitor monitor;
    
    // Get CPU usage
    double cpuUsage = monitor.getCPUUsage();
    std::cout << "CPU: " << cpuUsage << "%" << std::endl;
    
    // Get memory info
    auto memInfo = monitor.getMemoryUsage();
    std::cout << "Memory: " << memInfo.usagePercent << "%" << std::endl;
    
    // Benchmark a function
    double time = monitor.benchmark([]() {
        // Your code here
        for (int i = 0; i < 1000000; i++);
    }, 10);
    
    std::cout << "Execution time: " << time << " ms" << std::endl;
    
    return 0;
}
```

### Monitor Continuously

```cpp
PerformanceMonitor monitor;

// Monitor every 2 seconds, infinite iterations
monitor.monitor(2, 0);

// Monitor every 1 second, 10 iterations
monitor.monitor(1, 10);
```

## Use Cases

- **Development**: Monitor resource usage during development
- **Performance Testing**: Track system resources during load tests
- **Server Monitoring**: Lightweight monitoring for production servers
- **Debugging**: Identify memory leaks and CPU bottlenecks
- **Benchmarking**: Measure function execution times
- **System Administration**: Quick system health checks

## Platform Support

Currently supports:
- ✅ Linux (Ubuntu, Debian, CentOS, etc.)

Planned support:
- 🔄 macOS
- 🔄 Windows

## Performance

- **CPU Usage**: < 0.1% when monitoring
- **Memory Footprint**: < 5 MB
- **Binary Size**: < 100 KB
- **Update Latency**: < 10ms

## Building Options

### Debug Build

```bash
make CXXFLAGS="-std=c++11 -Wall -g"
```

### Optimized Build

```bash
make CXXFLAGS="-std=c++11 -Wall -O3 -march=native"
```

### Static Binary

```bash
g++ -std=c++11 -static -o performance_monitor performance_monitor.cpp -lpthread
```

## Requirements

- C++11 compatible compiler (GCC 4.8+, Clang 3.3+)
- Linux kernel 2.6+ (for /proc filesystem)
- pthread library

## Troubleshooting

### Permission Denied

```bash
# Make executable
chmod +x performance_monitor
```

### Missing pthread

```bash
# Install development tools
sudo apt-get install build-essential
```

## Contributing

Contributions are welcome! Please feel free to submit pull requests, report bugs, or suggest features.

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Author

Created by x0VIER - Systems Programming & Performance Tools

## Roadmap

- [ ] Add disk I/O monitoring
- [ ] Implement network traffic monitoring
- [ ] Add process list with resource usage
- [ ] Create configuration file support
- [ ] Add logging to file
- [ ] Implement alerts for threshold violations
- [ ] Add macOS support
- [ ] Add Windows support
- [ ] Create GUI version with Qt
- [ ] Add remote monitoring capabilities

## Alternatives

For more features, consider:

- **htop**: Interactive process viewer
- **glances**: Cross-platform monitoring tool
- **nmon**: Performance monitoring for AIX and Linux
- **atop**: Advanced system and process monitor
