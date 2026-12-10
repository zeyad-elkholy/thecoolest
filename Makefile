CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -I.

BISON    := bison
FLEX     := flex

TARGET := compiler
OBJS   := main.o parser.o lex.yy.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

parser.cpp parser.hpp &: parser.y ast.hpp
	$(BISON) -Wall -d -o parser.cpp parser.y

lex.yy.cpp: lexer.l parser.hpp driver.hpp
	$(FLEX) -o $@ lexer.l

main.o: main.cpp driver.hpp parser.hpp ast.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o $@

parser.o: parser.cpp parser.hpp driver.hpp ast.hpp
	$(CXX) $(CXXFLAGS) -c parser.cpp -o $@

lex.yy.o: lex.yy.cpp parser.hpp driver.hpp ast.hpp
	$(CXX) $(CXXFLAGS) -c lex.yy.cpp -o $@

clean:
	rm -f $(TARGET) $(OBJS) lex.yy.cpp parser.cpp parser.hpp parser.output
