#include <gtest/gtest.h>
#include <string>
#include <fstream>
#include <cstdio>
#include <vector>
#include <thread>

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

// Include parse_chunk logic simulation or test chunking logic
LogCounts parse_chunk_test(const std::string& filepath, std::streampos start_pos, std::streampos end_pos, std::streampos file_size) {
    LogCounts counts;
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open()) return counts;

    if (start_pos > 0) {
        file.seekg(start_pos);
        char ch;
        while (file.get(ch)) {
            if (ch == '\n') break;
        }
        if (file) {
            start_pos = file.tellg();
        } else {
            return counts;
        }
    }

    if (end_pos < file_size) {
        file.seekg(end_pos);
        char ch;
        while (file.get(ch)) {
            end_pos = file.tellg();
            if (ch == '\n') break;
        }
    } else {
        end_pos = file_size;
    }

    if (start_pos >= file_size || start_pos >= end_pos) {
        return counts;
    }

    file.seekg(start_pos);
    std::string line;
    while (file.tellg() != -1 && file.tellg() <= end_pos) {
        std::streampos before_getline = file.tellg();
        if (!std::getline(file, line)) break;
        if (line.find("INFO") != std::string::npos) {
            counts.info++;
        } else if (line.find("WARN") != std::string::npos) {
            counts.warn++;
        } else if (line.find("ERROR") != std::string::npos) {
            counts.error++;
        }
        std::streampos pos = file.tellg();
        if (pos == -1 || pos >= end_pos || pos == before_getline) break;
    }
    return counts;
}

TEST(LogParserTest, CountsCorrectly) {
    std::string filename = "test_sample.log";
    {
        std::ofstream out(filename, std::ios::binary);
        out << "[2026-12-11 10:00:01] INFO Application started\n"
            << "[2026-12-11 10:00:02] WARN Low memory warning\n"
            << "[2026-12-11 10:00:03] ERROR Failed to connect to database\n"
            << "[2026-12-11 10:00:04] INFO Request processed successfully\n"
            << "[2026-12-11 10:00:05] ERROR Null pointer exception\n";
    }

    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    std::streamsize file_size = file.tellg();
    file.close();

    LogCounts counts = parse_chunk_test(filename, 0, file_size, file_size);
    std::remove(filename.c_str());

    EXPECT_EQ(counts.info, 2);
    EXPECT_EQ(counts.warn, 1);
    EXPECT_EQ(counts.error, 2);
}

TEST(LogParserTest, EmptyLog) {
    std::string filename = "empty_sample.log";
    {
        std::ofstream out(filename, std::ios::binary);
    }
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    std::streamsize file_size = file.tellg();
    file.close();

    LogCounts counts = parse_chunk_test(filename, 0, file_size, file_size);
    std::remove(filename.c_str());

    EXPECT_EQ(counts.info, 0);
    EXPECT_EQ(counts.warn, 0);
    EXPECT_EQ(counts.error, 0);
}

TEST(LogParserTest, EdgeCasesWithoutNewlineAndLongLines) {
    std::string filename = "edge_sample.log";
    {
        std::ofstream out(filename, std::ios::binary);
        out << "[2026-12-11 10:00:01] INFO Start\n"
            << "[2026-12-11 10:00:02] ERROR Long line without trailing newline";
    }

    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    std::streamsize file_size = file.tellg();
    file.close();

    // Single chunk test covering entire file without newline
    LogCounts counts = parse_chunk_test(filename, 0, file_size, file_size);
    std::remove(filename.c_str());

    EXPECT_EQ(counts.info, 1);
    EXPECT_EQ(counts.error, 1);
}

// removed main since gtest_main provides it

