CXX = g++
CPPFLAGS = -Iinclude
CXXFLAGS = -std=c++11 -Wall -Wextra -Wpedantic -O2
LDFLAGS =

PROGRAMA = monedas
BUILD_DIR = build

FUENTES = $(wildcard src/*.cc)

OBJETOS = $(patsubst src/%.cc,$(BUILD_DIR)/%.o,$(FUENTES))

DEPENDENCIAS = $(OBJETOS:.o=.d)

.PHONY: all clean doc

all: $(PROGRAMA)

$(PROGRAMA): $(OBJETOS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $(OBJETOS)

$(BUILD_DIR)/%.o: src/%.cc
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPENDENCIAS)

clean:
	rm -rf $(BUILD_DIR) $(PROGRAMA)