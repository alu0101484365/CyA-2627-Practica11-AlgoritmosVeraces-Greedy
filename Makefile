CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

monedas: main.o cambio_monedas.o
	$(CXX) $(CXXFLAGS) main.o cambio_monedas.o -o monedas

main.o: main.cc cambio_monedas.h
	$(CXX) $(CXXFLAGS) -c main.cc

cambio_monedas.o: cambio_monedas.cc cambio_monedas.h
	$(CXX) $(CXXFLAGS) -c cambio_monedas.cc

.PHONY: clean
clean:
	rm -f monedas main.o cambio_monedas.o