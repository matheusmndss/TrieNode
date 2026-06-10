#include "TrieNode.hpp"
#include "Game.hpp"

TrieNode::TrieNode(){
    isEndOfTitle = false;
    for(int i = 0; i< ALPHABET_SIZE; i++){
        children[i] = nullptr;
    }
    game = nullptr;
}

TrieNode::~TrieNode(){
    for (int i = 0; i<ALPHABET_SIZE; i++){
        if(children[i] != nullptr){
            delete children[i];
        }
    }
}