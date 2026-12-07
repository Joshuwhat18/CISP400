CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

Mandelbrot: main.o ComplexPlane.o
	$(CXX) main.o ComplexPlane.o -o Mandelbrot $(LIBS)

main.o: main.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c main.cpp

ComplexPlane.o: ComplexPlane.cpp ComplexPlane.h
	$(CXX) $(CXXFLAGS) -c ComplexPlane.cpp

clean:
	rm -f *.o Mandelbrot

