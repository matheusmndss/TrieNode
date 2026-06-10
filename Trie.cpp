#include <iostream>
#include "Trie.hpp"
#include <vector>
#include <algorithm> // Apenas para std::min, já que não pode usar std::sort

Trie::Trie(){
    root = new TrieNode();
}

Trie::~Trie(){
    limparNode(root);
}

// Calcula o índice (0-25 para letras, 26-35 para números)
int Trie::getCharIndex(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a';       
    if (c >= '0' && c <= '9') return c - '0' + 26;  
    return -1; // Retorno seguro para identificar erro se houver caractere inválido
}

bool Trie::insert(Game* game){
    if (game == nullptr) return false;
    TrieNode* curr = root;
    std::string titulo = toSearchKey(game->getTitle());
    
    for(char c : titulo){
        int idx = getCharIndex(c);
        if (idx == -1) continue; // Pula caracteres inválidos caso existam
        
        if(curr->children[idx] == nullptr){
            curr->children[idx] = new TrieNode();
        }
        curr = curr->children[idx];
    }
    curr->game = game;
    curr->isEndOfTitle = true;
    return true;
}

bool Trie::contains(std::string title){
    TrieNode* curr = root;
    title = toSearchKey(title);
    for(char c: title){
        int idx = getCharIndex(c);
        if (idx == -1 || curr->children[idx] == nullptr) return false;
        curr = curr->children[idx];
    }
    return curr->isEndOfTitle;
}

void Trie::coletar(TrieNode* node, std::vector<Game*> &jogos){
    if(node == nullptr) return;
    if(node->isEndOfTitle){
        jogos.push_back(node->game);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++){
        coletar(node->children[i], jogos);
    }
}

std::vector<Game*> Trie::autocomplete(std::string prefix, int k){
    if(k <= 0) return {};
    
    prefix = toSearchKey(prefix);
    TrieNode* curr = root;
    
    for (char c: prefix){
        int idx = getCharIndex(c);
        if (idx == -1 || curr->children[idx] == nullptr) return {};
        curr = curr->children[idx];
    }
    
    std::vector<Game*> games;
    // aplicar dfs agora que percorra todo TrieNode e nos retorne os jogos
    coletar(curr, games);
    
    // agora basta ordenar da forma exigida
    sortResults(games);
    
    //representar a nossa saida
    if (games.size() > (size_t)k) {
        games.resize(k);
    }
    
    return games;
}

std::string Trie::toSearchKey(std::string text){
    std::string newText = "";
    for (char c: text){
        if(c >= 'A' && c <= 'Z'){
            newText += (char)(c + 32); // Transforma em minúscula
        }
        else if(c >= 'a' && c <= 'z'){
            newText += c;
        }
        else if(c >= '0' && c <= '9'){
            newText += c;
        }
        // Espaços são ignorados e não entram na string final
    }
    return newText;
}

void Trie::sortResults(std::vector<Game*>& games){
    int numero_elementos = games.size();
    for(int i = 0; i < numero_elementos - 1; i++){
        for (int j = 0; j < numero_elementos - i - 1; j++){
            bool trocar = false;

            if(games[j]->getPopularity() < games[j+1]->getPopularity()){
                trocar = true;
            }
            else if(games[j]->getPopularity() == games[j+1]->getPopularity()){
                if(!ordemAlfabetica(games[j], games[j+1])){
                    trocar = true;
                } 
            }
            if(trocar){
                Game* temp = games[j];
                games[j] = games[j+1];
                games[j+1] = temp;
            }
        }
    }
}

bool Trie::ordemAlfabetica(Game* jogo1, Game* jogo2){
    // essa funcao vai comparar qual dos jogos vem na frente na ordenação por ordem alfabetica. 
    // true: jogo1 vem na frente
    // false: caso contrario
    std::string titulo1 = toSearchKey(jogo1->getTitle());
    std::string titulo2 = toSearchKey(jogo2->getTitle());
    int menor = std::min(titulo1.size(), titulo2.size());
    for (int i = 0; i< menor; i++){
        if (titulo1[i] > titulo2[i]) return false;
        if(titulo1[i] < titulo2[i]) return true; 
    }
    return titulo1.size() < titulo2.size();
}


void Trie::limparNode(TrieNode* root){
    if(root == nullptr) return;
    for(int i = 0; i < ALPHABET_SIZE; i++){
        limparNode(root->children[i]);
    }
    delete root;
}