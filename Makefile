CXX = g++
CXXFLAGS = -std=c++11 -Wall

maze: maze.cpp
	$(CXX) $(CXXFLAGS) maze.cpp -o maze

run: maze
	./maze

clean:
	rm -f maze output.txt
