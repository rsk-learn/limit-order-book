CXX      = clang++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -Wshadow -O2 -Isrc

BUILD    = build
SRC      = src
TESTS    = tests

TARGET   = $(BUILD)/lob
TEST_BIN = $(BUILD)/tests

OBJS = \
    $(BUILD)/main.o \
    $(BUILD)/Book.o \
    $(BUILD)/Order.o

all: $(TARGET)

# ------------------------
# Link main executable
# ------------------------
$(TARGET): $(OBJS)
	$(CXX) -o $@ $^

# ------------------------
# Compile main.cpp (root)
# ------------------------
$(BUILD)/main.o: main.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ------------------------
# Compile src/*.cpp
# ------------------------
$(BUILD)/%.o: $(SRC)/%.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ------------------------
# Build tests
# ------------------------
test: $(BUILD)/test_lob.o $(BUILD)/Book.o $(BUILD)/Order.o
	$(CXX) -o $(TEST_BIN) $^

$(BUILD)/test_lob.o: $(TESTS)/test_lob.cpp
	mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)
