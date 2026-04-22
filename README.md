# Árvore Binária de Busca com Persistência Parcial

## Linguagem
C++ (C++11 ou superior)

## Como compilar e executar

```bash
make build
make run
# Ou com outro arquivo de entrada:
make run INPUT="outro_arquivo.txt"
```

Ou manualmente:
```bash
g++ -o programa.exe "ABB (1).cpp"
./programa.exe entrada.txt
```

## Estruturas

Todas as estruturas e funções estão no arquivo `ABB (1).cpp`.

### `struct No`
Representa um nó da árvore binária de busca.
- `valor` — valor inteiro armazenado no nó
- `prof` — profundidade do nó (raiz = 0)
- `esq` — ponteiro para o filho esquerdo
- `dir` — ponteiro para o filho direito
- `pai` — ponteiro para o nó pai

### `class ABB`
Implementa a árvore binária de busca com as seguintes funções:

- `inserir(int valor)` — insere um valor na posição correta da ABB
- `remover(int valor)` — remove um nó com o valor dado (trata nó folha, nó com 1 filho e nó com 2 filhos)
- `buscar(int valor)` — busca um nó com o valor dado e retorna o ponteiro
- `sucessor(No* no)` — retorna o sucessor in-order (usado na remoção com 2 filhos)
- `sucessorMaior(int valor)` — retorna o nó com o menor valor estritamente maior que o valor dado (usado pelo comando SUC)
- `copiar()` — cria uma cópia completa (deep copy) da árvore para persistência
- `imprimir()` — imprime os elementos em ordem crescente no formato `valor,profundidade`
- `atualizarProf(No* no)` — recalcula as profundidades após remoção
- `liberar()` — desaloca todos os nós da árvore

### `main`
Lê o arquivo de entrada passado como argumento e processa os comandos:
- `INC x` — copia a árvore atual, insere x, cria nova versão
- `REM x` — copia a árvore atual, remove x, cria nova versão
- `SUC x v` — imprime o sucessor estritamente maior que x na versão v
- `IMP v` — imprime todos os elementos da versão v no formato `valor,profundidade`

O vetor `versoes[100]` armazena até 100 versões da árvore (persistência por cópia).
# advancedDE
