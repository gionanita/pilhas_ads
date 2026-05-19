#include <iostream>
#include <climits> 
#include <cstdlib> 

using namespace std;

struct PilhaVetor {
    int dados[30];
    int topo; 
};

void empilharVetor(PilhaVetor &p, int valor) {
    if (p.topo < 29) { 
        p.topo++;
        p.dados[p.topo] = valor;
    }
}

int desempilharVetor(PilhaVetor &p) {
    int valor = p.dados[p.topo];
    p.topo--;
    return valor;
}

bool vaziaVetor(PilhaVetor p) {
    return p.topo == -1;
}

struct No {
    int dado;
    No* proximo;
};

struct PilhaLista {
    No* topo; 
};

void empilharLista(PilhaLista &p, int valor) {
    No* novoNo = new No();
    novoNo->dado = valor;
    novoNo->proximo = p.topo; 
    p.topo = novoNo;          
}

int desempilharLista(PilhaLista &p) {
    No* temp = p.topo;
    int valor = temp->dado;
    p.topo = p.topo->proximo; 
    delete temp;              
    return valor;
}

bool vaziaLista(PilhaLista p) {
    return p.topo == NULL; 
}

int main() {
    PilhaVetor pVetorPar;
    PilhaVetor pVetorImpar;
    
    pVetorPar.topo = -1;
    pVetorImpar.topo = -1;
    
    int anterior = INT_MIN; 
    int totalDigitados = 0;
    const int LIMITE = 30;

    cout << "=== PARTE 1: EXECUTANDO COM PILHA DE VETOR ===" << endl;
    cout << "Digite " << LIMITE << " numeros inteiros em ordem CRESCENTE:\n" << endl;

    while (totalDigitados < LIMITE) {
        int atual;
        cout << "Digite o " << (totalDigitados + 1) << "o numero: ";
        cin >> atual;

        if (atual <= anterior) {
            cout << "[Erro] Digite um numero MAIOR que " << anterior << "!\n" << endl;
            continue;
        }

        if (atual % 2 == 0) {
            empilharVetor(pVetorPar, atual);
        } else {
            empilharVetor(pVetorImpar, atual);
        }

        anterior = atual;
        totalDigitados++;
    }

    cout << "\n--- VALORES DESEMPILHADOS DO VETOR (DECRESCENTE) ---" << endl;
    
    cout << "Pares: ";
    while (!vaziaVetor(pVetorPar)) {
        cout << desempilharVetor(pVetorPar) << " ";
    }
    cout << endl;

    cout << "Impares: ";
    while (!vaziaVetor(pVetorImpar)) {
        cout << desempilharVetor(pVetorImpar) << " ";
    }
    cout << "\n\n";

    PilhaLista pListaPar;
    PilhaLista pListaImpar;
    
    pListaPar.topo = NULL;
    pListaImpar.topo = NULL;
    
    anterior = INT_MIN; 
    totalDigitados = 0; 

    cout << "=== PARTE 2: EXECUTANDO COM PILHA DE LISTA ENCADEADA ===" << endl;
    cout << "Digite novamente " << LIMITE << " numeros em ordem CRESCENTE:\n" << endl;

    while (totalDigitados < LIMITE) {
        int atual;
        cout << "Digite o " << (totalDigitados + 1) << "o numero: ";
        cin >> atual;

        if (atual <= anterior) {
            cout << "[Erro] Digite um numero MAIOR que " << anterior << "!\n" << endl;
            continue;
        }

        if (atual % 2 == 0) {
            empilharLista(pListaPar, atual);
        } else {
            empilharLista(pListaImpar, atual);
        }

        anterior = atual;
        totalDigitados++;
    }

    cout << "\n--- VALORES DESEMPILHADOS DA LISTA ---" << endl;
    
    cout << "Pares: ";
    while (!vaziaLista(pListaPar)) {
        cout << desempilharLista(pListaPar) << " ";
    }
    cout << endl;

    cout << "Impares: ";
    while (!vaziaLista(pListaImpar)) {
        cout << desempilharLista(pListaImpar) << " ";
    }
    cout << endl;

    system("pause"); 
    return 0;
}