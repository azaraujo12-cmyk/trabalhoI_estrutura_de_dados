#include <iostream>
#include "grafo.hpp"

using namespace std;

int main() {

    Grafo grafo;
    int opcao;
    int verticeInicial;
 // Le o grafo que esta salvo no arquivo.
    grafo.lerArquivo("dados/grafo.txt");

    cout << "Numero de vertices:"
    << grafo.getNumeroVertices() << endl;
    cout << "Numero de aresta:"
    << grafo.getNumeroArestas() << endl;
// Permite escolher como o grafo sera representado.
     cout << "\nEscolha a representacao do grafo:\n";
    cout << "1 - Matriz de adjacencia\n";
    cout << "2 - Lista de adjacencia\n";
    cout << "Opcao: ";
    cin >> opcao;
// Cria e imprime a representacao escolhida.
    if (opcao == 1) {
        grafo.criarMatrizAdjacencia();
       cout << "Matriz de adjacencia criada com sucesso." << endl;
       //grafo.imprimirMatrizAdjacencia();
    }
    else if (opcao == 2) {
        grafo.criarListaAdjacencia();
        cout << "Lista de adjacencia criada com sucesso." << endl;
        //grafo.imprimirListaAdjacencia();
    }
    else {
        cout << "Opcao invalida." << endl;
        return 1;
    }


    // Menu com as funcionalidades da Avaliacao III.
    int opcaoAvaliacao3;

    cout << "\nFuncionalidades da Avaliacao III:\n";
    cout << "1 - Verificar se o grafo e 2-colorivel\n";
    cout << "2 - Encontrar a menor cor disponivel para um vertice\n";
    cout << "3 - Continuar com as funcionalidades anteriores\n";
    cout << "Opcao: ";
    cin >> opcaoAvaliacao3;

    if (opcaoAvaliacao3 == 1) {

        if (grafo.ehDoisColorivel()) {
            cout << "\nO grafo e 2-colorivel." << endl;
        } else {
            cout << "\nO grafo nao e 2-colorivel." << endl;
        }

    }
   
else if (opcaoAvaliacao3 == 2) {

    int vertice;
    int quantidade;
    vector<int> coloracao(grafo.getNumeroVertices(), 0);

    cout << "\nDigite o vertice que deseja colorir: ";
    cin >> vertice;

    cout << "Quantos vertices ja possuem cor? ";
    cin >> quantidade;

    for (int i = 0; i < quantidade; i++) {

        int v;
        int cor;

        cout << "Digite o vertice e sua cor: ";
        cin >> v >> cor;

        if (v >= 1 && v <= grafo.getNumeroVertices() && cor > 0) {
            coloracao[v - 1] = cor;
        } else {
            cout << "Vertice ou cor invalida." << endl;
            return 1;
        }
    }

    int cor = grafo.menorCorDisponivel(
        vertice,
        coloracao
    );

    if (cor == -1) {
        cout << "Vertice invalido ou coloracao incorreta." << endl;
    } else {
        cout << "Menor cor disponivel: " << cor << endl;
    }
}

    else if (opcaoAvaliacao3 != 3) {
        cout << "Opcao invalida." << endl;
        return 1;
    }

    cin.ignore();
cout << "\nGrafo carregado. Consulte a memoria no Gerenciador de Tarefas.";
cout << "\nPressione ENTER para continuar...";
cin.get();

cout << "\nIniciando teste de tempo da BFS..." << endl;

double tempoLista = grafo.testarTempoBFS(2, 100);
cout << "Tempo medio da BFS usando lista: "
     << tempoLista << " ms" << endl;

//double tempoMatriz = grafo.testarTempoBFS(1, 100);
//cout << "Tempo medio da BFS usando matriz: "
    // << tempoMatriz << " ms" << endl;

 // Calcula as estatisticas e salva em um arquivo.
    grafo.gerarEstatisticas("dados/estatisticas.txt");

    cout << "\nDigite o vertice inicial da BFS: ";
    cin >> verticeInicial;
 // Executa a busca em largura e salva os resultados.
    grafo.buscaLargura(
        verticeInicial,
        "dados/resultado_bfs.txt",
        opcao
    );

  // Declara as variaveis para calcular a distancia.   
int origem;
int destino;
 // Solicita os dois vertices para calcular a distancia.
cout << "\nDigite o vertice de origem: ";
cin >> origem;

cout << "Digite o vertice de destino: ";
cin >> destino;
// Calcula a menor distancia entre os vertices. 
int distancia = grafo.calcularDistancia(
    origem, destino, opcao
);
 // Mostra a distancia ou informa que nao existe caminho.
if (distancia >= 0) {
    cout << "Distancia entre os vertices: "
         << distancia << endl;
} else {
    cout << "Nao foi encontrado um caminho entre os vertices."
         << endl;
}

// Executa o Dijkstra usando vetor

    /* int verticeDijkstra;

    cout << "\nDigite o vertice inicial do Dijkstra: ";
    cin >> verticeDijkstra;

    grafo.dijkstraVetor(
        verticeDijkstra,
        opcao,
        "dados/resultado_dijkstra_vetor.txt"
    );*/

    // Executa o Dijkstra usando heap
    int verticeDijkstra = 2722;
    cout << "\nExecutando Dijkstra com heap..." << endl;
    
grafo.dijkstraHeap(
    verticeDijkstra,
    opcao,
    "dados/resultado_dijkstra_heap.txt"
);
/*
// Comparacao de desempenho do Dijkstra
cout << "\nIniciando comparacao de desempenho..." << endl;

pair<double, double> tempos =
    grafo.testarTempoDijkstra(opcao, 30);

cout << "\nResultados da comparacao:" << endl;

cout << "Tempo medio usando vetor: "
     << tempos.first << " ms" << endl;

cout << "Tempo medio usando heap: "
     << tempos.second << " ms" << endl;

    return 0;*/
}