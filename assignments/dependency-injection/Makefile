CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
GTEST    = /opt/homebrew

all: orders tests/run_tests

orders: main.cpp OrderProcessor.cpp SmtpEmailChannel.cpp *.hpp
	$(CXX) $(CXXFLAGS) main.cpp OrderProcessor.cpp SmtpEmailChannel.cpp -lcurl -o orders

tests/run_tests: tests/*.cpp tests/*.hpp OrderProcessor.cpp *.hpp
	$(CXX) $(CXXFLAGS) -I$(GTEST)/include tests/OrderProcessorTest.cpp OrderProcessor.cpp \
		-L$(GTEST)/lib -lgtest -lgtest_main -o tests/run_tests

test: tests/run_tests
	./tests/run_tests

clean:
	rm -f orders tests/run_tests
