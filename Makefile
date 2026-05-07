INPUT = entrada.txt

build: ABB.cpp
	g++ -o programa.exe ABB.cpp

run: programa.exe
	./programa.exe $(INPUT)
