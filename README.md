# Sistema de Autocomplete de Jogos com Trie

Este projeto implementa um sistema de busca textual por prefixo (*autocomplete*) focado num catálogo de jogos. A solução foi desenvolvida do zero em **C++**, utilizando uma estrutura de dados de árvore **Trie** otimizada para buscas rápidas com tratamento de strings e ordenação manual customizada.

O projeto foi desenvolvido como parte da disciplina de **Estruturas de Dados** da **FGV EMAp**.

## 🚀 Como Funciona

### 1. Alfabeto Otimizado (36 Caracteres)
Para evitar o desperdício de memória clássico das Tries (como alocar matrizes de 256 posições para a tabela ASCII completa), restringimos o tamanho do alfabeto em cada nó para apenas **36 posições**:
* Índices `0` a `25`: Letras minúsculas de `a` a `z`.
* Índices `26` a `35`: Dígitos numéricos de `0` a `9`.

### 2. Normalização de Chaves (`toSearchKey`)
O sistema é totalmente tolerante a variações na entrada do utilizador. Antes de qualquer inserção ou busca, o texto é tratado da seguinte forma:
* **Case-Insensitive:** Letras maiúsculas são convertidas para minúsculas de forma automática.
* **Ignora Espaços:** Espaços em branco são ignorados e descartados. O prefixo `"Half l"` gera a mesma chave que `"halfl"`, mapeando perfeitamente para o jogo *Half Life*.

### 3. Busca e Ordenação Manual
Ao digitar um prefixo, o algoritmo caminha pela árvore até ao nó final do prefixo. A partir dali, dispara uma busca em profundidade (**DFS**) recursiva na subárvore para recolher todos os jogos candidatos.

Como o uso de `std::sort` estava proibido, o vetor resultante é ordenado manualmente através de uma lógica estável de **Bubble Sort** que segue os critérios:
1. **Popularidade:** Ordem decrescente de popularidade.
2. **Ordem Alfabética:** Critério de desempate caso dois jogos tenham exatamente a mesma popularidade.

---

## 🛠️ Restrições de Projeto Respeitadas

* ❌ **Sem STL para Estruturas:** Proibido o uso de `std::map`, `std::unordered_map` ou similares para substituir a Trie.
* ❌ **Sem Funções Prontas de Ordenação:** Proibido o uso de `std::sort`.
* 💾 **Sem Duplicação de Memória:** A Trie armazena apenas ponteiros (`Game*`) que apontam diretamente para a base de dados global alocada no início do programa.

---

## 💻 Como Compilar e Rodar

O código está modularizado e foi desenhado para compilar de forma simples pelo terminal através do `g++`.

### Compilação
No terminal, executa o seguinte comando:
```bash
g++ main.cpp Game.cpp Trie.cpp GamesDatabase.cpp -o app

