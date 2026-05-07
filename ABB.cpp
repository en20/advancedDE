#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <set>

#define MaxVersion 100

using namespace std;

struct No {
    int valor;
    int prof;
    No* esq;
    No* dir;
};

class ABB {
private:
    No* roots[MaxVersion];
    int versaoAtual;

    // Cria um novo no
    No* novoNo(int valor, int prof) {
        No* n = new No;
        n->valor = valor;
        n->prof = prof;
        n->esq = nullptr;
        n->dir = nullptr;
        return n;
    }

    // Cria uma copia rasa de um no (mantém os mesmos ponteiros filhos),
    // usada durante o node copying: copiamos o no e redirecionamos apenas
    // o filho que esta no caminho da modificacao.
    No* copiarNo(No* original, int prof) {
        No* copia = new No;
        copia->valor = original->valor;
        copia->prof = prof;
        copia->esq = original->esq;
        copia->dir = original->dir;
        return copia;
    }

    // Insercao com node copying.
    // Percorre o caminho raiz -> posicao de insercao. Copia cada no do caminho
    // (shallow copy) e redireciona o ponteiro filho que leva ao proximo no do
    // caminho. Nos fora do caminho sao compartilhados com a versao anterior.
    // Retorna a nova raiz da versao resultante.
    No* inserirNC(No* raiz, int valor, int prof) {
        if (raiz == nullptr) return novoNo(valor, prof);

        if (valor == raiz->valor) return raiz;

        No* copia = copiarNo(raiz, prof);

        if (valor < raiz->valor) {
            copia->esq = inserirNC(raiz->esq, valor, prof + 1);
        } else {
            copia->dir = inserirNC(raiz->dir, valor, prof + 1);
        }

        return copia;
    }

    // Encontra o menor no de uma subarvore (para substituicao no caso 2 filhos)
    No* minNo(No* no) {
        while (no->esq != nullptr) no = no->esq;
        return no;
    }

    // Remocao com node copying.
    // Percorre o caminho raiz -> posicao de remocao. Copia cada no do caminho
    // (shallow copy) e redireciona o ponteiro filho que leva ao proximo no do
    // caminho. Nos fora do caminho sao compartilhados com a versao anterior.
    // Retorna a nova raiz da versao resultante.
    No* removerNC(No* raiz, int valor) {
        if (raiz == nullptr) return nullptr;

        if (valor < raiz->valor) {
            No* copia = copiarNo(raiz, raiz->prof);
            copia->esq = removerNC(raiz->esq, valor);
            return copia;
        } else if (valor > raiz->valor) {
            No* copia = copiarNo(raiz, raiz->prof);
            copia->dir = removerNC(raiz->dir, valor);
            return copia;
        }

        // Encontrou o no a remover
        if (raiz->esq == nullptr && raiz->dir == nullptr) return nullptr;
        if (raiz->esq == nullptr) return raiz->dir;
        if (raiz->dir == nullptr) return raiz->esq;

        // Dois filhos: substitui pelo sucessor in-order
        No* suc = minNo(raiz->dir);
        No* copia = copiarNo(raiz, raiz->prof);
        copia->valor = suc->valor;
        copia->dir = removerNC(raiz->dir, suc->valor);
        return copia;
    }

    // Imprime a arvore em ordem (recursivo)
    void imprimirRec(No* no, bool& primeiro, ofstream& saida) {
        if (no == nullptr) return;
        imprimirRec(no->esq, primeiro, saida);
        if (!primeiro) saida << " ";
        saida << no->valor << "," << no->prof;
        primeiro = false;
        imprimirRec(no->dir, primeiro, saida);
    }

    // Coleta todos os ponteiros de nos de uma subarvore num conjunto
    void coletarNos(No* no, set<No*>& todos) {
        if (no == nullptr) return;
        todos.insert(no);
        coletarNos(no->esq, todos);
        coletarNos(no->dir, todos);
    }

public:
    ABB() : versaoAtual(0) {
        for (int i = 0; i < MaxVersion; i++) roots[i] = nullptr;
    }

    ~ABB() {
        liberar();
    }

    // Retorna a versao atual
    int getVersaoAtual() const {
        return versaoAtual;
    }

    // Retorna a raiz valida para a versao pedida.
    // Se versao invalida -> usa a mais recente.
    No* getRaiz(int versao) {
        if (versao < 0 || versao > versaoAtual)
            return roots[versaoAtual];
        return roots[versao];
    }

    // Insere um valor, criando uma nova versao
    void inserir(int valor) {
        roots[versaoAtual + 1] = inserirNC(roots[versaoAtual], valor, 0);
        versaoAtual++;
    }

    // Remove um valor, criando uma nova versao
    void remover(int valor) {
        roots[versaoAtual + 1] = removerNC(roots[versaoAtual], valor);
        versaoAtual++;
    }

    // Encontra o sucessor maior de um valor na versao indicada
    int sucessorMaior(int valor, int versao) {
        int melhor = 1000000000;
        No* atual = getRaiz(versao);
        while (atual != nullptr) {
            if (atual->valor > valor) {
                melhor = atual->valor;
                atual = atual->esq;
            } else {
                atual = atual->dir;
            }
        }
        return melhor;
    }

    // Imprime a arvore de uma versao no arquivo de saida
    void imprimir(int versao, ofstream& saida) {
        No* raiz = getRaiz(versao);
        if (raiz == nullptr) { saida << "(vazia)"; return; }
        bool primeiro = true;
        imprimirRec(raiz, primeiro, saida);
    }

    // Libera todos os nos de todas as versoes.
    // Como node copying compartilha nos entre versoes, usamos um conjunto
    // para evitar double-free.
    void liberar() {
        set<No*> todos;
        for (int i = 0; i <= versaoAtual; i++) {
            coletarNos(roots[i], todos);
            roots[i] = nullptr;
        }
        for (No* no : todos) {
            delete no;
        }
        versaoAtual = 0;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <arquivo_entrada.txt>" << endl;
        return 1;
    }

    ifstream arquivo(argv[1]);
    if (!arquivo.is_open()) {
        cerr << "Erro ao abrir arquivo: " << argv[1] << endl;
        return 1;
    }

    // Arquivo de saida: mesmo nome do arquivo de entrada, com extensao _saida.txt.
    string nomeEntrada(argv[1]);
    string nomeSaida;
    size_t ponto = nomeEntrada.rfind('.');
    if (ponto != string::npos)
        nomeSaida = nomeEntrada.substr(0, ponto) + "_saida.txt";
    else
        nomeSaida = nomeEntrada + "_saida.txt";

    ofstream saida(nomeSaida);
    if (!saida.is_open()) {
        cerr << "Erro ao criar arquivo de saida: " << nomeSaida << endl;
        return 1;
    }

    ABB arvore;

    string linha;
    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;
        istringstream iss(linha);
        string op;
        iss >> op;

        if (op == "INC") {
            int v; iss >> v;
            arvore.inserir(v);
        } else if (op == "REM") {
            int v; iss >> v;
            arvore.remover(v);
        } else if (op == "IMP") {
            int versao; iss >> versao;
            saida << "IMP " << versao << "\n";
            arvore.imprimir(versao, saida);
            saida << "\n";
        } else if (op == "SUC") {
            int valor, versao; iss >> valor >> versao;
            saida << "SUC " << valor << " " << versao << "\n";
            int suc = arvore.sucessorMaior(valor, versao);
            if (suc == 1000000000) saida << "infinito\n"; else saida << suc << "\n";
        }
    }

    arquivo.close();
    saida.close();

    return 0;
}
