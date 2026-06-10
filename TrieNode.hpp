#ifndef TRIENODE_HPP
#define TRIENODE_HPP

#include "Game.hpp"

#ifndef ALPHABET_SIZE
#define ALPHABET_SIZE 36
#endif

class TrieNode {
public:
    TrieNode* children[ALPHABET_SIZE];
    bool isEndOfTitle;
    Game* game;

    // Inicializa tudo zerado/falso
    TrieNode() {
        isEndOfTitle = false;
        game = nullptr;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            children[i] = nullptr;
        }
    }

    ~TrieNode() {}
};

#endif