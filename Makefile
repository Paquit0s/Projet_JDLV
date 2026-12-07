CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = jeu_de_la_vie
TEST_TARGET = run_tests

SRCS = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.hpp)
TEST_SRCS = tests/test_grille.cpp src/EtatCellule.cpp src/RegleConway.cpp src/Cellule.cpp src/Grille.cpp src/Fichier.cpp

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET) data/grille_initiale.txt

test: $(TEST_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)
