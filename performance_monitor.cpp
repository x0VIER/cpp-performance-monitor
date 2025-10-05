#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <thread>
#include <iomanip>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <unistd.h>
#endif

class PerformanceMonitor {
private:
    std::chrono::steady_clock::time_point startTime;
    
public:
    PerformanceMonitor() {
        startTime = std::chrono::steady_clock::now();
    }
    
    // Get CPU usage (Linux)
    double getCPUUsage() {
#ifdef __linux__
        static unsigned long long lastTotalUser = 0, lastTotalUserLow = 0;
        static unsigned long long lastTotalSys = 0, lastTotalIdle = 0;
        
        std::ifstream file("/proc/stat");
        std::string line;
        std::getline(file, line);
        
        unsigned long long totalUser, totalUserLow, totalSys, totalIdle;
        std::istringstream iss(line);
        std::string cpu;
        iss >> cpu >> totalUser >> totalUserLow >> totalSys >> totalIdle;
        
        if (lastTotalUser == 0) {
            lastTotalUser = totalUser;
            lastTotalUserLow = totalUserLow;
            lastTotalSys = totalSys;
            lastTotalIdle = totalIdle;
            return 0.0;
        }
        
        unsigned long long total = (totalUser - lastTotalUser) + 
                                  (totalUserLow - lastTotalUserLow) + 
                                  (totalSys - lastTotalSys);
        double percent = total;
        total += (totalIdle - lastTotalIdle);
        percent /= total;
        percent *= 100.0;
        
        lastTotalUser = totalUser;
        lastTotalUserLow = totalUserLow;
        lastTotalSys = totalSys;
        lastTotalIdle = totalIdle;
        
        return percent;
#else
        return 0.0; // Not implemented for other platforms
#endif
    }
    
    // Get memory usage
    struct MemoryInfo {
        unsigned long long totalMemory;
        unsigned long long freeMemory;
        unsigned long long usedMemory;
        double usagePercent;
    };
    
    MemoryInfo getMemoryUsage() {
        MemoryInfo info = {0, 0, 0, 0.0};
        
#ifdef __linux__
        struct sysinfo si;
        if (sysinfo(&si) == 0) {
            info.totalMemory = si.totalram * si.mem_unit;
            info.freeMemory = si.freeram * si.mem_unit;
            info.usedMemory = info.totalMemory - info.freeMemory;
            info.usagePercent = (double)info.usedMemory / info.totalMemory * 100.0;
        }
#endif
        
        return info;
    }
    
    // Get process memory usage
    unsigned long long getProcessMemory() {
#ifdef __linux__
        std::ifstream file("/proc/self/status");
        std::string line;
        
        while (std::getline(file, line)) {
            if (line.find("VmRSS:") == 0) {
                std::istringstream iss(line);
                std::string label;
                unsigned long long memory;
                iss >> label >> memory;
                return memory * 1024; // Convert KB to bytes
            }
        }
#endif
        return 0;
    }
    
    // Format bytes to human-readable format
    std::string formatBytes(unsigned long long bytes) {
        const char* units[] = {"B", "KB", "MB", "GB", "TB"};
        int unit = 0;
        double size = static_cast<double>(bytes);
        
        while (size >= 1024.0 && unit < 4) {
            size /= 1024.0;
            unit++;
        }
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << size << " " << units[unit];
        return oss.str();
    }
    
    // Get uptime
    std::string getUptime() {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::seconds>(now - startTime);
        
        long seconds = duration.count();
        long hours = seconds / 3600;
        seconds %= 3600;
        long minutes = seconds / 60;
        seconds %= 60;
        
        std::ostringstream oss;
        oss << hours << "h " << minutes << "m " << seconds << "s";
        return oss.str();
    }
    
    // Print progress bar
    void printProgressBar(double percent, int width = 50) {
        int filled = static_cast<int>(percent / 100.0 * width);
        
        std::cout << "[";
        for (int i = 0; i < width; i++) {
            if (i < filled) {
                std::cout << "█";
            } else {
                std::cout << "░";
            }
        }
        std::cout << "] " << std::fixed << std::setprecision(1) << percent << "%";
    }
    
    // Display system metrics
    void displayMetrics() {
        std::cout << "\n" << std::string(70, '=') << "\n";
        std::cout << "SYSTEM PERFORMANCE MONITOR\n";
        std::cout << std::string(70, '=') << "\n\n";
        
        // CPU Usage
        double cpuUsage = getCPUUsage();
        std::cout << "🖥️  CPU Usage:     ";
        printProgressBar(cpuUsage);
        std::cout << "\n\n";
        
        // Memory Usage
        MemoryInfo memInfo = getMemoryUsage();
        std::cout << "💾 Memory Usage:  ";
        printProgressBar(memInfo.usagePercent);
        std::cout << "\n";
        std::cout << "   Total:         " << formatBytes(memInfo.totalMemory) << "\n";
        std::cout << "   Used:          " << formatBytes(memInfo.usedMemory) << "\n";
        std::cout << "   Free:          " << formatBytes(memInfo.freeMemory) << "\n\n";
        
        // Process Memory
        unsigned long long procMem = getProcessMemory();
        std::cout << "📊 Process Memory: " << formatBytes(procMem) << "\n\n";
        
        // Uptime
        std::cout << "⏱️  Monitor Uptime: " << getUptime() << "\n";
        
        std::cout << std::string(70, '=') << "\n";
    }
    
    // Monitor continuously
    void monitor(int intervalSeconds = 2, int iterations = 0) {
        std::cout << "Starting performance monitoring...\n";
        std::cout << "Press Ctrl+C to stop\n\n";
        
        int count = 0;
        while (iterations == 0 || count < iterations) {
            // Clear screen (Unix/Linux)
#ifdef __linux__
            std::cout << "\033[2J\033[1;1H";
#endif
            
            displayMetrics();
            
            std::this_thread::sleep_for(std::chrono::seconds(intervalSeconds));
            count++;
        }
    }
    
    // Benchmark function execution time
    template<typename Func>
    double benchmark(Func func, int iterations = 1) {
        auto start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < iterations; i++) {
            func();
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        
        return duration.count() / 1000.0; // Return milliseconds
    }
};

// Example benchmark function
void exampleWorkload() {
    volatile int sum = 0;
    for (int i = 0; i < 1000000; i++) {
        sum += i;
    }
}

int main(int argc, char* argv[]) {
    PerformanceMonitor monitor;
    
    // Parse command line arguments
    int interval = 2;
    int iterations = 0;
    bool benchmarkMode = false;
    
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "-i") == 0 || std::strcmp(argv[i], "--interval") == 0) {
            if (i + 1 < argc) {
                interval = std::atoi(argv[++i]);
            }
        } else if (std::strcmp(argv[i], "-n") == 0 || std::strcmp(argv[i], "--iterations") == 0) {
            if (i + 1 < argc) {
                iterations = std::atoi(argv[++i]);
            }
        } else if (std::strcmp(argv[i], "-b") == 0 || std::strcmp(argv[i], "--benchmark") == 0) {
            benchmarkMode = true;
        } else if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            std::cout << "Performance Monitor - System resource monitoring tool\n\n";
            std::cout << "Usage: " << argv[0] << " [OPTIONS]\n\n";
            std::cout << "Options:\n";
            std::cout << "  -i, --interval N    Update interval in seconds (default: 2)\n";
            std::cout << "  -n, --iterations N  Number of iterations (0 = infinite, default: 0)\n";
            std::cout << "  -b, --benchmark     Run benchmark mode\n";
            std::cout << "  -h, --help          Show this help message\n\n";
            std::cout << "Examples:\n";
            std::cout << "  " << argv[0] << " -i 5                # Update every 5 seconds\n";
            std::cout << "  " << argv[0] << " -i 1 -n 10          # 10 iterations, 1 second interval\n";
            std::cout << "  " << argv[0] << " --benchmark         # Run benchmark tests\n";
            return 0;
        }
    }
    
    if (benchmarkMode) {
        std::cout << "\n" << std::string(70, '=') << "\n";
        std::cout << "BENCHMARK MODE\n";
        std::cout << std::string(70, '=') << "\n\n";
        
        std::cout << "Running benchmark...\n";
        double time = monitor.benchmark(exampleWorkload, 10);
        std::cout << "✅ Completed 10 iterations in " << std::fixed 
                  << std::setprecision(2) << time << " ms\n";
        std::cout << "   Average: " << time / 10.0 << " ms per iteration\n\n";
        
        return 0;
    }
    
    // Start monitoring
    monitor.monitor(interval, iterations);
    
    return 0;
}
