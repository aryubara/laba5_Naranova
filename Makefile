CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
TARGET = rpsls_game
SRCS = main.cpp Game.cpp SmartBot.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Game.h Move.h SmartBot.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Game.o: Game.cpp Game.h Move.h SmartBot.h
	$(CXX) $(CXXFLAGS) -c Game.cpp

SmartBot.o: SmartBot.cpp SmartBot.h Move.h
	$(CXX) $(CXXFLAGS) -c SmartBot.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
