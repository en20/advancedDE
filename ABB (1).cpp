#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

#define MaxVersion 100

using namespace std;

struct No {
    int valor;
    int prof;
    No* esq;
    No* dir;
    No* pai;
};

class ABB {
    private:
        No* raiz;

        void liberarRec(No* no){
            if(no == nullptr) return;
            liberarRec(no->esq);
            liberarRec(no->dir);
            delete no;
        }

        void imprimirRec(No* no, bool& primeiro){
            if(no == nullptr) return;
            imprimirRec(no->esq, primeiro);
            if(!primeiro) cout << " ";
            cout << no->valor << "," << no->prof;
            primeiro = false;
            imprimirRec(no->dir, primeiro);
        }

        No* copiarRec(No* no, No* pai, int prof) {
            if (no == nullptr) return nullptr;
            No* novo = new No;
            novo->valor = no->valor;
            novo->prof  = prof;
            novo->pai   = pai;
            novo->esq   = copiarRec(no->esq, novo, prof + 1);
            novo->dir   = copiarRec(no->dir, novo, prof + 1);
            return novo;
        }

    public:
        ABB() { raiz = nullptr; }
        ABB(No* r) { raiz = r; }
        ~ABB() { liberar(); }

        No* getRaiz() { return raiz; }

        ABB* copiar() {
            No* novaRaiz = copiarRec(raiz, nullptr, 0);
            return new ABB(novaRaiz);
        }

        void inserir(int valor){
            No* novo = new No;
            novo->valor = valor;
            novo->esq = nullptr;
            novo->dir = nullptr;
            novo->pai = nullptr;

            if (raiz == nullptr) {
                novo->prof = 0;
                raiz = novo;
            } else {
                No* atual = raiz;
                No* anterior;
                while (true) {
                    anterior = atual;
                    if (valor < atual->valor) {
                        atual = atual->esq;
                        if (atual == nullptr) {
                            anterior->esq = novo;
                            novo->pai = anterior;
                            novo->prof = anterior->prof + 1;
                            return;
                        }
                    } else {
                        atual = atual->dir;
                        if (atual == nullptr) {
                            anterior->dir = novo;
                            novo->pai = anterior;
                            novo->prof = anterior->prof + 1;
                            return;
                        }
                    }
                }
            }
        }

        No* buscar(int valor){
            if (raiz == nullptr) return nullptr;

            No* atual = raiz;
            while (atual != nullptr && atual->valor != valor) {
                if (valor < atual->valor)
                    atual = atual->esq;
                else
                    atual = atual->dir;
            }
            return atual;
        }

        // Sucessor para remoção: menor valor na subárvore direita
        No* sucessor(No* no){
            No* atual = no->dir;
            while (atual->esq != nullptr) {
                atual = atual->esq;
            }
            return atual;
        }

        // Encontra o menor valor estritamente maior que 'valor' na árvore
        // O valor não precisa estar na árvore
        No* sucessorMaior(int valor){
            No* atual = raiz;
            No* melhor = nullptr;
            while (atual != nullptr) {
                if (atual->valor > valor) {
                    melhor = atual;
                    atual = atual->esq;
                } else {
                    atual = atual->dir;
                }
            }
            return melhor;
        }

        void remover(int valor){
            No* atual = buscar(valor);

            if (atual == nullptr) return;

            if (atual->esq == nullptr && atual->dir == nullptr) {
                if (atual == raiz) {
                    raiz = nullptr;
                } else if (atual->pai->esq == atual) {
                    atual->pai->esq = nullptr;
                } else {
                    atual->pai->dir = nullptr;
                }
                delete atual;
            } else if (atual->esq == nullptr) {
                if (atual == raiz) {
                    raiz = atual->dir;
                    raiz->prof = 0;
                    raiz->pai = nullptr;
                } else {
                    atual->dir->pai = atual->pai;
                    atual->dir->prof = atual->prof;
                    if (atual->pai->esq == atual)
                        atual->pai->esq = atual->dir;
                    else
                        atual->pai->dir = atual->dir;
                }
                // Atualizar profundidades da subárvore promovida
                atualizarProf(atual->dir);
                delete atual;
            } else if (atual->dir == nullptr) {
                if (atual == raiz) {
                    raiz = atual->esq;
                    raiz->prof = 0;
                    raiz->pai = nullptr;
                } else {
                    atual->esq->pai = atual->pai;
                    atual->esq->prof = atual->prof;
                    if (atual->pai->esq == atual)
                        atual->pai->esq = atual->esq;
                    else
                        atual->pai->dir = atual->esq;
                }
                atualizarProf(atual->esq);
                delete atual;
            } else {
                No* suc = sucessor(atual);
                atual->valor = suc->valor;

                No* sucPai = suc->pai;
                No* sucDir = suc->dir;
                if (sucPai->esq == suc)
                    sucPai->esq = sucDir;
                else
                    sucPai->dir = sucDir;

                if (sucDir != nullptr) {
                    sucDir->pai = sucPai;
                }
                delete suc;
                // Recalcular profundidades se necessário
                if (sucDir != nullptr)
                    atualizarProf(sucDir);
            }
        }

        void atualizarProf(No* no) {
            if (no == nullptr) return;
            if (no->pai != nullptr)
                no->prof = no->pai->prof + 1;
            else
                no->prof = 0;
            atualizarProf(no->esq);
            atualizarProf(no->dir);
        }

        void imprimir(){
            bool primeiro = true;
            imprimirRec(raiz, primeiro);
            cout << endl;
        }

        void liberar(){
            liberarRec(raiz);
            raiz = nullptr;
        }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <arquivo_entrada.txt>" << endl;
        return 1;
    }

    ifstream arquivo(argv[1]);
    if (!arquivo.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << argv[1] << endl;
        return 1;
    }

    ABB* versoes[MaxVersion];
    int versaoAtual = 0;

    for (int i = 0; i < MaxVersion; i++) versoes[i] = nullptr;
    versoes[0] = new ABB();

    string linha;
    while (getline(arquivo, linha)) {
        istringstream iss(linha);
        string operacao;
        iss >> operacao;

        if (operacao == "INC") {
            int valor;
            iss >> valor;
            // Copia a versão atual e insere na nova
            ABB* nova = versoes[versaoAtual]->copiar();
            nova->inserir(valor);
            versaoAtual++;
            versoes[versaoAtual] = nova;

        } else if (operacao == "REM") {
            int valor;
            iss >> valor;
            // Copia a versão atual e remove na nova
            ABB* nova = versoes[versaoAtual]->copiar();
            nova->remover(valor);
            versaoAtual++;
            versoes[versaoAtual] = nova;

        } else if (operacao == "SUC") {
            int valor, versao;
            iss >> valor >> versao;
            cout << "SUC " << valor << " " << versao << endl;

            // Se a versão não existe, usar a mais recente
            int v = (versao > versaoAtual) ? versaoAtual : versao;

            No* suc = versoes[v]->sucessorMaior(valor);
            if (suc == nullptr)
                cout << "infinito" << endl;
            else
                cout << suc->valor << endl;

        } else if (operacao == "IMP") {
            int versao;
            iss >> versao;
            cout << "IMP " << versao << endl;

            // Se a versão não existe, usar a mais recente
            int v = (versao > versaoAtual) ? versaoAtual : versao;

            versoes[v]->imprimir();
        }
    }

    arquivo.close();

    // Liberar memória
    for (int i = 0; i <= versaoAtual; i++) {
        if (versoes[i] != nullptr) {
            versoes[i]->liberar();
            delete versoes[i];
            versoes[i] = nullptr;
        }
    }

    return 0;
}
