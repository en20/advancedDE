INPUT = entrada.txt

build: "ABB (1).cpp"
	g++ -o programa.exe "ABB (1).cpp"

run: programa.exe
	./programa.exe $(INPUT)
