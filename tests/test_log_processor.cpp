#include <gtest/gtest.h>
#include <string>
#include <fstream>
#include <cstdio>

// Declare parsing helper or test core logic via file parsing
// Let's create a temporary log file and test single/multi threaded or parsing logic.

struct LogCounts {
    long long info = 0;
    long long warn = 0;
    long long error = 0;
};

LogCounts parse_string_content(const std::string& content) {
    LogCounts counts;
    size_t pos = 0;
    while (pos < content.length()) {
        size_t next_pos = content.find('\n', pos);
        if (next_pos == std::string::npos) next_pos = content.length();
        std::string line = content.substr(pos, next_pos - pos);
        
        if (line.find("INFO") != std::string::npos) {
            counts.info++;
        } else if (line.find("WARN") != std::string::npos) {
            counts.warn++;
        } else if (line.find("ERROR") != std::string::npos) {
            counts.error++;
        }
        pos = next_pos + 1;
    }
    return counts;
}

TEST(LogParserTest, CountsCorrectly) {
    std::string sample_log = 
        "[2026-12-11 10:00:01] INFO Application started\n"
        "[2026-12-11 10:00:02] WARN Low memory warning\n"
        "[2026-12-11 10:00:03] ERROR Failed to connect to database\n"
        "[2026-12-11 10:00:04] INFO Request processed successfully\n"
        "[2026-12-11 10:00:05] ERROR Null pointer exception\n";

    LogCounts counts = parse_string_content(sample_log);

    EXPECT_EQ(counts.info, 2);
    EXPECT_EQ(counts.warn, 1);
    EXPECT_EQ(counts.error, 2);
}

TEST(LogParserTest, EmptyLog) {
    LogCounts counts = parse_string_content("");
    EXPECT_EQ(counts.info, 0);
    EXPECT_EQ(counts.warn, 0);
    EXPECT_EQ(counts.error, 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
