#include <iostream>
#include <limits>
#include "Residuo.hpp"
#include "fila_residuos.hpp"
#include "arvore_residuos.hpp"

using namespace std;

#ifdef _WIN32
#include <windows.h>
void pausa(int segundos = 1) {
    Sleep(segundos * 1000);
}
#else
#include <unistd.h>
void pausa(int segundos = 1) {
    sleep(segundos);
}
#endif

void enterParaContinuar() {
    cout << "\nPressione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void mostrarIntroducao() {
    cout << "=============================================\n";
    cout << "          ECO CITY - SIMULADOR SUSTENTAVEL\n";
    cout << "=============================================\n\n";
    
    cout << "HISTORIA:\n";
    cout << "Voce foi nomeado prefeito da cidade de Verdevale!\n";
    cout << "Sua missao e transformar esta cidade em um exemplo de sustentabilidade.\n\n";
    
    cout << "COMO JOGAR:\n";
    cout << "1. Digite os residuos que chegam na cidade\n";
    cout << "2. Use: 0=ORGANICO, 1=RECICLAVEL, 2=REJEITO\n";
    cout << "3. O sistema processara automaticamente\n\n";
    
    enterParaContinuar();
    system("cls");
}

int lerInteiroValido(const string& mensagem, int min, int max) {
    int valor;
    while (true) {
        cout << mensagem;
        cin >> valor;
        
        if (cin.fail() || valor < min || valor > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Valor invalido! Digite entre " << min << " e " << max << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
    }
}

float lerFloatValido(const string& mensagem, float min, float max) {
    float valor;
    while (true) {
        cout << mensagem;
        cin >> valor;
        
        if (cin.fail() || valor < min || valor > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Valor invalido! Digite entre " << min << " e " << max << " kg.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
    }
}

string getNomeTipo(Residuo::Tipo tipo) {
    switch(tipo) {
        case Residuo::ORGANICO: return "ORGANICO";
        case Residuo::RECICLAVEL: return "RECICLAVEL";
        case Residuo::REJEITO: return "REJEITO";
        default: return "DESCONHECIDO";
    }
}

void merge(Residuo r[], int inicio, int meio, int fim) {
    Residuo temp[10];
    int i = inicio, j = meio + 1, k = 0;
    while (i <= meio && j <= fim) {
        if (r[i].peso <= r[j].peso) temp[k++] = r[i++];
        else temp[k++] = r[j++];
    }
    while (i <= meio) temp[k++] = r[i++];
    while (j <= fim) temp[k++] = r[j++];
    for (i = 0; i < k; i++) r[inicio + i] = temp[i];
}

void mergeSort(Residuo r[], int inicio, int fim) {
    if (inicio < fim) {
        int meio = (inicio + fim) / 2;
        cout << "Dividindo de " << inicio << " ate " << fim << "\n";
        pausa(1);
        mergeSort(r, inicio, meio);
        mergeSort(r, meio + 1, fim);
        merge(r, inicio, meio, fim);
        cout << "Juntando de " << inicio << " ate " << fim << "\n";
        pausa(1);
    }
}

int main() {
    mostrarIntroducao();

    Fila f;
    inicializar(&f);
    arvore a;
    inicializar(&a);

    int quantidade = lerInteiroValido("Quantos residuos deseja adicionar? (1-10): ", 1, 10);

    cout << "\nAdicionando na fila:\n";
    pausa(1);
    
    for (int i = 0; i < quantidade; i++) {
        cout << "\n=== RESIDUO " << i+1 << " ===\n";
        
        int tipo = lerInteiroValido("Tipo (0=Organico, 1=Reciclavel, 2=Rejeito): ", 0, 2);
        float peso = lerFloatValido("Peso (kg, 0.1-100.0): ", 0.1f, 100.0f);

        Residuo r;
        r.tipo = static_cast<Residuo::Tipo>(tipo);
        r.peso = peso;
        
        enfileirar(&f, r);
        cout << "[OK] Residuo adicionado: " << getNomeTipo(r.tipo) << " (" << r.peso << "kg)\n";
        pausa(1);
    }

    cout << "\n\n=== FILA DE RESIDUOS ===\n";
    imprimir(&f);
    enterParaContinuar();

    cout << "\n=== PROCESSAMENTO ===\n";
    cout << "Processando residuos...\n";
    pausa(2);
    
    Residuo removido;
    Residuo residuos[10];
    int i = 0;
    int pontuacao = 0;

    while (remover(&f, removido)) {
        cout << "[PROCESSANDO] Removido: Tipo " << removido.tipo << " (" << getNomeTipo(removido.tipo) 
             << "), Peso " << removido.peso << "kg\n";
        pausa(1);
        
        inserir(&a, removido);
        residuos[i++] = removido;
        pontuacao += 5;
        
        cout << "[ARMAZENADO] Adicionado na arvore de armazenamento\n";
        pausa(1);
    }

    cout << "\n=== ARVORE DE ARMAZENAMENTO ===\n";
    imprimir(&a);
    enterParaContinuar();

    if (i > 0) {
        cout << "\n=== ORDENACAO POR PESO ===\n";
        cout << "Iniciando ordenacao MergeSort...\n";
        pausa(2);
        
        mergeSort(residuos, 0, i-1);
        
        cout << "\n=== RESULTADO ORDENADO ===\n";
        for (int j = 0; j < i; j++) {
            cout << "[ORDENADO] Tipo " << residuos[j].tipo << " (" << getNomeTipo(residuos[j].tipo) 
                 << "), Peso " << residuos[j].peso << "kg\n";
            pausa(1);
        }
    }

    cout << "\n=== PONTUACAO FINAL ===\n";
    pausa(1);
    cout << "Pontuacao: " << pontuacao << " pontos";
    if (i > 0) {
        cout << " (" << pontuacao/i << " por residuo)\n";
    }
    pausa(1);
    cout << "Recicle para ajudar!\n\n";
    pausa(1);

    cout << "=== ESTATISTICAS FINAIS ===\n";
    pausa(1);
    cout << "Total de residuos processados: " << i << endl;
    pausa(1);
    cout << "Pontuacao total: " << pontuacao << " pontos\n";
    pausa(1);
    
    if (i > 0) {
        cout << "Media por residuo: " << pontuacao/i << " pontos\n";
        pausa(1);
    }

    cout << "\nObrigado por contribuir com a sustentabilidade!\n";
    cout << "=============================================\n";

    return 0;
}