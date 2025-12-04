CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude
LDFLAGS = -lm

all:
	@mkdir -p obj
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -c src/endereco.cpp -o obj/endereco.o
	$(CXX) $(CXXFLAGS) -c src/logradouro.cpp -o obj/logradouro.o
	$(CXX) $(CXXFLAGS) -c src/palavra.cpp -o obj/palavra.o
	$(CXX) $(CXXFLAGS) -c src/consulta.cpp -o obj/consulta.o
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o
	$(CXX) obj/endereco.o obj/logradouro.o obj/palavra.o obj/consulta.o obj/main.o -o bin/tp3.out $(LDFLAGS)

clean:
	rm -rf obj/*.o bin/tp3.out

.PHONY: all clean