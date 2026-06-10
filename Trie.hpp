#ifndef TRIE_HPP
#define TRIE_HPP

#include "TrieNode.hpp"
#include "Game.hpp"
#include <vector>


class Trie{

private:

    TrieNode* root;
    int getCharIndex(char c);
    void limparNode(TrieNode* root);

public:

    Trie();
    ~Trie();

    bool insert(Game* game);
    bool contains(std::string title);
    void coletar(TrieNode* node, std::vector<Game*> &jogos);
    std::vector<Game*> autocomplete(std::string prefix, int k);
    std::string toSearchKey(std::string text);
    void sortResults(std::vector<Game*>& games);
    bool ordemAlfabetica(Game* jogo1, Game* jogo2);
    
};
#endif