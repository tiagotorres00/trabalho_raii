#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Contagem {
    long linhas = 0;
    long palavras = 0;
    long caracteres = 0;
};

// Classe so para mostrar quando o destrutor e chamado (usa cerr pra nao
// misturar com a saida normal)
class Rastro {
    string nome;
public:
    Rastro(const string& n) : nome(n) { cerr << "[trace] abrindo " << nome << endl; }
    ~Rastro() { cerr << "[trace] fim do escopo de " << nome << " (arquivo fechado)" << endl; }
};

// codigos de retorno
const int OK = 0;
const int ERRO_ABERTURA = 1;
const int ERRO_MARCADOR = 2;
const int ERRO_LEITURA = 3;

int processaArquivo(const string& nome, Contagem& resultado) {
    ifstream arq(nome);               // aquisicao do recurso (construtor)
    Rastro rastro(nome);

    if (!arq.is_open()) {
        return ERRO_ABERTURA;         // retorno antecipado, nada a fechar
    }

    arq.exceptions(ios::badbit);      // erro de leitura vira excecao

    Contagem tmp;                     // so copia pro resultado se der certo
    string linha;
    while (getline(arq, linha)) {
        if (linha.find("#ERRO#") != string::npos) {
            return ERRO_MARCADOR;     // retorno antecipado, o destrutor do ifstream fecha o arquivo
        }
        tmp.linhas++;
        tmp.caracteres += linha.size();   // conta bytes (sem o \n)

        istringstream iss(linha);
        string palavra;
        while (iss >> palavra) {
            tmp.palavras++;
        }
    }

    resultado = tmp;
    return OK;
}   // aqui o ifstream e destruido e o arquivo fecha sozinho

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " arquivo1 [arquivo2 ...]" << endl;
        return 1;
    }

    Contagem total;
    int ok = 0, falhas = 0;

    cout << "Arquivo | Linhas | Palavras | Caracteres" << endl;
    for (int i = 1; i < argc; i++) {
        string nome = argv[i];
        Contagem c;
        int status;

        try {
            status = processaArquivo(nome, c);
        } catch (const ios_base::failure& e) {
            status = ERRO_LEITURA;
        }

        if (status == OK) {
            cout << nome << " | " << c.linhas << " | " << c.palavras << " | " << c.caracteres << endl;
            total.linhas += c.linhas;
            total.palavras += c.palavras;
            total.caracteres += c.caracteres;
            ok++;
        } else if (status == ERRO_ABERTURA) {
            cout << nome << " -> ERRO: nao foi possivel abrir o arquivo" << endl;
            falhas++;
        } else if (status == ERRO_MARCADOR) {
            cout << nome << " -> ERRO: encontrada a sequencia #ERRO#, arquivo ignorado" << endl;
            falhas++;
        } else {
            cout << nome << " -> ERRO: falha na leitura" << endl;
            falhas++;
        }
    }

    cout << "----" << endl;
    cout << "Processados com sucesso: " << ok << " | Com erro: " << falhas << endl;
    cout << "TOTAL | " << total.linhas << " | " << total.palavras << " | " << total.caracteres << endl;
    return 0;
}
