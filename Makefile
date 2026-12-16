CXX = g++
CXXFLAGS = -std=c++17 -pthread -O3 -Iextern/googletest/googletest/include

all: bin/log_processor bin/test_log_processor

bin/log_processor: src/main.cpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) src/main.cpp -o bin/log_processor

bin/test_log_processor: tests/test_log_processor.cpp extern/googletest/googletest/src/gtest-all.cc extern/googletest/googletest/src/gtest_main.cc
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -Iextern/googletest/googletest tests/test_log_processor.cpp extern/googletest/googletest/src/gtest-all.cc extern/googletest/googletest/src/gtest_main.cc -o bin/test_log_processor

test: bin/test_log_processor
	./bin/test_log_processor

clean:
	rm -rf bin data/large_sample.log
