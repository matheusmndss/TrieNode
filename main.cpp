#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include "Game.hpp"
#include "GamesDatabase.hpp"
#include "Trie.hpp"

int main(int argc, char* argv[]) {

    if (argc < 3) {
        std::cerr << "Erro: Argumentos insuficientes." << std::endl;
        std::cerr << "Uso correto: " << argv[0] << " <k> <prefixo>" << std::endl;
        return 1;
    }

    int k = std::atoi(argv[1]);
    if (k <= 0) {
        std::cerr << "Erro: O valor de k deve ser um inteiro positivo." << std::endl;
        return 1;
    }

    std::string prefix = argv[2];


    Trie arvore;

    // Percorre o GamesDatabase e insere os jogos na árvore
    for (int i = 0; i < numberOfGames; i++) {
        // Passa o endereço de cada jogo do array global para a Trie
        arvore.insert(&games[i]);
    }

    // Chama o autocomplete (que já filtra os top 'k' e ordena internamente)
    std::vector<Game*> resultados = arvore.autocomplete(prefix, k);

    // Exibição da saída
    if (resultados.empty()) {
        std::cout << "No results found" << std::endl;
    } else {
        for (Game* g : resultados) {
            std::cout << g->getTitle() << " | " 
                      << g->getShortDescription() << " | " 
                      << g->getPopularity() << std::endl;
        }
    }

    return 0;
}