#include <iostream>
using namespace std;

struct No {
    int chave;
    No* esquerda;
    No* direita;
};

No* criarNo(int chave) {
    No* novo = new No;
    novo->chave = chave;
    novo->esquerda = nullptr;
    novo->direita = nullptr;
    return novo;
}

No* inserir(No* raiz, int chave) {
    if (raiz == nullptr) {
        return criarNo(chave);
    }

    if (chave < raiz->chave) {
        raiz->esquerda = inserir(raiz->esquerda, chave);
    } else if (chave > raiz->chave) {
        raiz->direita = inserir(raiz->direita, chave);
    }

    return raiz;
}

bool buscar(No* raiz, int chave) {
    if (raiz == nullptr) {
        return false;
    }

    if (chave == raiz->chave) {
        return true;
    } else if (chave < raiz->chave) {
        return buscar(raiz->esquerda, chave);
    } else {
        return buscar(raiz->direita, chave);
    }
}

void preOrdem(No* raiz) {
    if (raiz == nullptr) return;
    cout << raiz->chave << " ";
    preOrdem(raiz->esquerda);
    preOrdem(raiz->direita);
}

void emOrdem(No* raiz) {
    if (raiz == nullptr) return;
    emOrdem(raiz->esquerda);
    cout << raiz->chave << " ";
    emOrdem(raiz->direita);
}

void posOrdem(No* raiz) {
    if (raiz == nullptr) return;
    posOrdem(raiz->esquerda);
    posOrdem(raiz->direita);
    cout << raiz->chave << " ";
}

No* encontrarMinimo(No* raiz) {
    while (raiz->esquerda != nullptr) {
        raiz = raiz->esquerda;
    }
    return raiz;
}

No* remover(No* raiz, int chave) {
    if (raiz == nullptr) {
        return nullptr;
    }

    if (chave < raiz->chave) {
        raiz->esquerda = remover(raiz->esquerda, chave);
    } else if (chave > raiz->chave) {
        raiz->direita = remover(raiz->direita, chave);
    } else {
        if (raiz->esquerda == nullptr && raiz->direita == nullptr) {
            delete raiz;
            return nullptr;
        }
        else if (raiz->esquerda == nullptr) {
            No* filho = raiz->direita;
            delete raiz;
            return filho;
        }
        else if (raiz->direita == nullptr) {
            No* filho = raiz->esquerda;
            delete raiz;
            return filho;
        }
        else {
            No* sucessor = encontrarMinimo(raiz->direita);
            raiz->chave = sucessor->chave;
            raiz->direita = remover(raiz->direita, sucessor->chave);
        }
    }

    return raiz;
}

void liberarArvore(No* raiz) {
    if (raiz == nullptr) return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    delete raiz;
}

int main() {
    No* raiz = nullptr;

    int chaves[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(chaves) / sizeof(chaves[0]);

    cout << "=== Insercao ===" << endl;
    cout << "Chaves inseridas, em ordem: ";
    for (int i = 0; i < n; i++) {
        cout << chaves[i] << " ";
        raiz = inserir(raiz, chaves[i]);
    }
    cout << endl << endl;

    cout << "=== Percursos ===" << endl;

    cout << "Pre-ordem : ";
    preOrdem(raiz);
    cout << endl;

    cout << "Em-ordem  : ";
    emOrdem(raiz);
    cout << " (sai em ordem crescente)" << endl;

    cout << "Pos-ordem : ";
    posOrdem(raiz);
    cout << endl << endl;

    cout << "=== Busca ===" << endl;
    int chavePresente = 40;
    int chaveAusente = 25;

    cout << "Buscar " << chavePresente << ": "
         << (buscar(raiz, chavePresente) ? "encontrada" : "nao encontrada") << endl;
    cout << "Buscar " << chaveAusente << ": "
         << (buscar(raiz, chaveAusente) ? "encontrada" : "nao encontrada") << endl << endl;

    cout << "=== Remocao ===" << endl;

    cout << "Remover 20 -> caso 1 (no folha)" << endl;
    raiz = remover(raiz, 20);
    cout << "Em-ordem apos remover 20: ";
    emOrdem(raiz);
    cout << endl;

    cout << "Remover 30 -> caso 2 (no com um filho, agora so tem o 40)" << endl;
    raiz = remover(raiz, 30);
    cout << "Em-ordem apos remover 30: ";
    emOrdem(raiz);
    cout << endl;

    cout << "Remover 50 -> caso 3 (no com dois filhos, era a raiz)" << endl;
    raiz = remover(raiz, 50);
    cout << "Em-ordem apos remover 50: ";
    emOrdem(raiz);
    cout << endl << endl;

    cout << "Pre-ordem final (mostra que 60 assumiu o lugar da raiz): ";
    preOrdem(raiz);
    cout << endl;

    liberarArvore(raiz);
    return 0;
}
