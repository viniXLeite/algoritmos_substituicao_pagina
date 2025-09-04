#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct Frame {
    int pagina;
    int uso; 
};


int simularFIFO(const vector<int>& refs, int size_quadro) {
    vector<int> tabela(size_quadro, -1);
    int miss = 0;
    int index = 0;

    for (int pagina : refs) {
        bool hit = false;
        for (int f : tabela) {
            if (f == pagina) {
                hit = true;
                break;
            }
        }
        if (!hit) {
            tabela[index] = pagina;
            index = (index + 1) % size_quadro;
            miss++;
        }
    }
    return miss;
}


int simularCLOCK(const vector<int>& refs, int size_quadro) {
    vector<Frame> tabela(size_quadro, {-1,0});
    int miss = 0;
    int ponteiro = 0;

    for (int pagina : refs) {
        bool hit = false;

        // Verifica HIT
        for (auto &f : tabela) {
            if (f.pagina == pagina) {
                f.uso = 1;
                hit = true;
                break;
            }
        }

        if (!hit) { // Page Fault
            while (true) {
                if (tabela[ponteiro].pagina == -1) {
                    tabela[ponteiro] = {pagina, 1};
                    ponteiro = (ponteiro + 1) % size_quadro;
                    break;
                }
                else if (tabela[ponteiro].uso == 0) {
                    tabela[ponteiro] = {pagina, 1};
                    ponteiro = (ponteiro + 1) % size_quadro;
                    break;
                }
                else {
                    tabela[ponteiro].uso = 0;
                    ponteiro = (ponteiro + 1) % size_quadro;
                }
            }
            miss++;
        }
    }
    return miss;
}

int main(int argc, char* argv[]) {
    if(argc < 4){
        cerr << "Uso: " << argv[0] << " <size_quadro> <page_size> <arquivo>" << endl;
        return 1;
    }

    int size_quadro = stoi(argv[1]);
    int page_size = stoi(argv[2]);
    string nomeArquivo = argv[3];

    cout << "Numero de quadros fisicos: " << size_quadro << endl;
    cout << "Tamanho da pagina: " << page_size << endl;
    cout << "Arquivo de entrada: " << nomeArquivo << endl;

    ifstream arquivo(nomeArquivo);
    if (!arquivo) {
        cerr << "Erro ao abrir o arquivo " << nomeArquivo << endl;
        return 1;
    }

    vector<int> pageNumbers;
    int endereco;
    while (arquivo >> endereco) {
        pageNumbers.push_back(endereco / page_size);
    }
    arquivo.close();

    cout << "Total de referencias: " << pageNumbers.size() << endl;

    int fifoFaults = simularFIFO(pageNumbers, size_quadro);
    int clockFaults = simularCLOCK(pageNumbers, size_quadro);

    cout << "Resultado FIFO:  " << fifoFaults << " page faults" << endl;
    cout << "Resultado CLOCK: " << clockFaults << " page faults" << endl;

    return 0;
}
