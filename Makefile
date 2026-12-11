CXX = g++
CXXFLAGS = -std=c++17 -pthread -O3

all: bin/log_processor bin/test_log_processor

bin/log_processor: src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/main.cpp -o bin/log_processor

bin/test_log_processor: tests/test_log_processor.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/test_log_processor.cpp -lgtest -lgtest_main -lpthread -o bin/test_log_processor

test: bin/test_log_processor
	./bin/test_log_processor

clean:
	rm -rf bin data/large_sample.log
