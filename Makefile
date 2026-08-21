CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinc

TARGET = bin/forex_bot
SRC = src/main.cpp src/forex_bot.cpp src/currency_handler.cpp
OBJ = $(SRC:src/%.cpp=bin/%.o)
LINK = -ldpp -lcurl

clean:
	rm -f bin/*.o $(TARGET)

GETCURRENCY: clean
GETCURRENCY: CXXFLAGS += -DGETCURRENCY
GETCURRENCY: $(TARGET) run

BOT: clean
BOT: CXXFLAGS += -DBOT
BOT: $(TARGET) run

bin/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ $(LINK)

run: $(TARGET)
	./$(TARGET)