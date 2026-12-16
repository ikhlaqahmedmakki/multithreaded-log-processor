#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <mutex>
#include <algorithm>

struct LogCounts {
    long long info = 0;
    long long warn = 0;
    long long error = 0;

    void add(const LogCounts& other) {
        info += other.info;
        warn += other.warn;
        error += other.error;
    }
};

// Function to parse a chunk of lines or stream with strict boundary alignment
LogCounts parse_chunk(const std::string& filepath, std::streampos start_pos, std::streampos end_pos, std::streampos file_size) {
    LogCounts counts;
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) return counts;

    // Align start_pos to the beginning of a line
    if (start_pos > 0) {
        file.seekg(start_pos);
        char ch;
        // If we are not at the very beginning, advance until we pass a newline
        // so this thread processes a full line starting right after that newline.
        while (file.get(ch)) {
            if (ch == '\n') {
                break;
            }
        }
        start_pos = file.tellg();
    }

    // Align end_pos to the end of a line (unless it reaches file_size)
    if (end_pos < file_size) {
        file.seekg(end_pos);
        char ch;
        // Read until the next newline so this chunk includes the complete line
        while (file.get(ch)) {
            end_pos = file.tellg();
            if (ch == '\n') {
                break;
            }
        }
    }

    if (start_pos >= file_size || start_pos >= end_pos) {
        return counts;
    }

    file.seekg(start_pos);
    std::string line;
    while (file.tellg() != -1 && file.tellg() <= end_pos) {
        if (!std::getline(file, line)) break;

        if (line.find("INFO") != std::string::npos) {
            counts.info++;
        } else if (line.find("WARN") != std::string::npos) {
            counts.warn++;
        } else if (line.find("ERROR") != std::string::npos) {
            counts.error++;
        }
        
        if (file.tellg() == -1) break;
    }

    return counts;
}

LogCounts run_single_threaded(const std::string& filepath) {
    LogCounts counts;
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filepath << std::endl;
        return counts;
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.find("INFO") != std::string::npos) {
            counts.info++;
        } else if (line.find("WARN") != std::string::npos) {
            counts.warn++;
        } else if (line.find("ERROR") != std::string::npos) {
            counts.error++;
        }
    }
    return counts;
}

LogCounts run_multi_threaded(const std::string& filepath, int num_threads) {
    std::ifstream file(filepath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filepath << std::endl;
        return LogCounts{};
    }

    std::streamsize file_size = file.tellg();
    file.close();

    if (file_size <= 0) return LogCounts{};

    std::streamsize chunk_size = file_size / num_threads;
    std::vector<std::thread> threads;
    std::vector<LogCounts> results(num_threads);

    for (int i = 0; i < num_threads; ++i) {
        std::streampos start_pos = i * chunk_size;
        std::streampos end_pos = (i == num_threads - 1) ? file_size : (i + 1) * chunk_size;

        threads.emplace_back([=, &results]() {
            results[i] = parse_chunk(filepath, start_pos, end_pos, file_size);
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    LogCounts total;
    for (const auto& r : results) {
        total.add(r);
    }
    return total;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Usage: " << argv[0] << " <--single|--multi> <logfile>\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string filepath = argv[2];

    if (mode == "--single") {
        auto start = std::chrono::high_resolution_clock::now();
        LogCounts counts = run_single_threaded(filepath);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;

        std::cout << "[Single-Threaded] INFO: " << counts.info 
                  << ", WARN: " << counts.warn 
                  << ", ERROR: " << counts.error << "\n";
        std::cout << "Time taken: " << duration.count() << " ms\n";
    } else if (mode == "--multi") {
        int num_threads = std::thread::hardware_concurrency();
        if (num_threads == 0) num_threads = 4;

        auto start = std::chrono::high_resolution_clock::now();
        LogCounts counts = run_multi_threaded(filepath, num_threads);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration = end - start;

        std::cout << "[Multi-Threaded (" << num_threads << " threads)] INFO: " << counts.info 
                  << ", WARN: " << counts.warn 
                  << ", ERROR: " << counts.error << "\n";
        std::cout << "Time taken: " << duration.count() << " ms\n";
    } else {
        std::cout << "Unknown mode: " << mode << "\n";
        return 1;
    }

    return 0;
}
