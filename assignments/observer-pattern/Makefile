CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

observer: main.cpp *.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o observer

run: observer
	./observer

clean:
	rm -f observer
