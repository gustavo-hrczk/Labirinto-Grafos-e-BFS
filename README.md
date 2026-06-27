# Labirinto com Grafos — Busca em Largura (BFS)

Resolvedor de labirintos em **C ANSI puro**, que modela o labirinto como
um grafo implícito e usa **Busca em Largura (BFS)** para encontrar
garantidamente o **menor caminho** entre a entrada e a saída — sem
bibliotecas externas, sem alocação dinâmica, sem dependências.

```
=== LABIRINTO RESOLVIDO ===

  *************************************************
  E@@@@@@.*...*@@@@@@@@@......*...........*.......*
  ******@.*.*.*@*******@*.*****.*****.***.***.*.*.*
  *.....@.*@@@@@....*.@@*.....*.....*.*.......*.*.*
  *.**.*@**@*******.*.@****.*.*****.*.*.**.****.*.*
  *.*...@@@@..*...*.*.@.....*.......*.*.*...*.....*
  *.***********.*.****@**************.***.*.*.*****
  *.............*.....@@@@@@@@@@@@@@........*.. * *
  ******.********.***.*************@*.*****.*** * *
  *.......*.......*.......*.......*@*...*.*.*     *
  ***.*.*.*.*.***.*.*****.***.***.*@***.*.*.*******
  *...*.....*...*...*.........*...*@@@*...*.*.....*
  *.*****.*****.*.*************.***.*@***.*.*.***.*
  *.*...*.*...*.*.*.....*.....*.*...*@....*.....*.*
  *.*.*.*.*.*.*.***.***.* ***.*.*.***@*.*********.*
  *...*.*.*.*.*.*...*...*   *.*.*....@..........*.*
  *..**.*.*.*.*.*.***.***** *.*****.*@***.*.***.*.*
  *...*...*.*.*.*.*...*...* *........@..*...*...*.*
  ***.*******.*.*.*.*.*.*.* *********@*******...*.*
  *...........*...*.....*..         *@@@@@@@@@@@@@S
  *************************************************

 Menor caminho encontrado: 76 passos.
```

---

## 📖 Sobre o projeto

Encontrar o caminho mais curto entre dois pontos é um problema clássico
com aplicações reais em navegação GPS, roteamento de redes, jogos e
robótica. Este projeto resolve essa classe de problema usando um
**labirinto em modo texto** como caso de estudo: dado um mapa com
paredes, caminhos livres, uma entrada e uma saída, o programa encontra
e exibe visualmente a rota mais curta possível.

A solução modela o labirinto como um **grafo não-direcionado**, onde:

- cada célula transitável é um **vértice**;
- duas células vizinhas (cima, baixo, esquerda, direita — sem
  diagonais) são conectadas por uma **aresta**;
- paredes não são vértices e não participam do grafo.

O grafo é **implícito**: não existe nenhuma lista de adjacência
armazenada em memória. A vizinhança entre dois vértices é calculada
dinamicamente, sob demanda, a cada passo da busca.

---

## 🗺️ Legenda do labirinto

| Caractere    | Significado                                                  |
|--------------|--------------------------------------------------------------|
| `*`          | Parede — célula bloqueada, não é vértice do grafo            |
| ` ` (espaço) | Caminho livre — célula transitável                           |
| `E`          | Entrada — vértice de origem da busca                         |
| `S`          | Saída — vértice de destino da busca                          |
| `.`          | Célula explorada pela busca, mas fora do menor caminho final |
| `@`          | Célula pertencente ao menor caminho real entre `E` e `S`     |

---

## ⚙️ Como funciona

### 1. Modelagem como grafo

O labirinto é armazenado como uma matriz de caracteres (`char[21][50]`).
A função `caminho_livre()` decide, em tempo real, se uma posição é um
vértice válido — checando os limites da matriz e a ausência de parede.
Não há pré-processamento: a estrutura do grafo "nasce" da própria
matriz, célula por célula, conforme a busca avança.

### 2. Busca em Largura (BFS)

A BFS explora o grafo em **camadas de distância crescente** a partir da
entrada. Como cada movimento tem custo igual a 1, a primeira vez que a
saída é alcançada, ela foi alcançada pela rota mais curta possível —
essa é a garantia matemática que torna a BFS adequada para este
problema, em vez de uma busca em profundidade (DFS) ou qualquer outra
heurística.

```c
int deslocarLinha[] = {-1,  1,  0,  0};  /* cima, baixo, esquerda, direita */
int deslocarColuna[] = { 0,  0, -1,  1};
```

Os quatro vizinhos de cada vértice são calculados a partir desses dois
vetores de deslocamento — um par `(deslocarLinha[i], deslocarColuna[i])`
representa uma direção completa.

### 3. Reconstrução do caminho

Durante a busca, uma matriz de predecessores (`pai[][]`) registra, para
cada vértice descoberto, de qual vértice ele foi alcançado. Ao encontrar
a saída, o programa percorre essa matriz de trás para frente — da saída
até a entrada — marcando cada célula do trajeto real e contando o
número total de passos.

---

## 🧱 Estruturas de dados

| Estrutura      | Papel                                                                       |
|----------------|-----------------------------------------------------------------------------|
| `Posicao`      | Struct com `linha` e `coluna` — representa um vértice do grafo              |
| `Fila`         | Fila circular (FIFO) que garante a ordem correta de processamento da BFS    |
| `visitado[][]` | Matriz de controle que evita reprocessar vértices e previne laços infinitos |
| `pai[][]`      | Matriz de predecessores usada para reconstruir o menor caminho              |

---

## 🚀 Como executar

Requer apenas um compilador C compatível com o padrão ANSI (C90).

```bash
gcc -ansi -Wall -Wextra -pedantic -o labirinto labirinto.c
./labirinto
```

No Windows, o programa usa `system("cls")` para limpar a tela entre a
exibição do labirinto original e do resolvido — funciona nativamente em
qualquer terminal do Windows, sem dependências adicionais.

---

## 🛠️ Características técnicas

- **C ANSI puro** — compila sem warnings com `-ansi -Wall -Wextra -pedantic`.
- **Zero alocação dinâmica** — todas as estruturas usam arrays de
  tamanho fixo, dimensionados para o pior caso teórico.
- **Zero dependências externas** — usa apenas `stdio.h`, `stdlib.h` e
  `string.h` da biblioteca padrão.
- **Labirinto configurável** — qualquer mapa de até 21×49 caracteres
  pode ser usado, bastando substituir o array de strings no `main`.
- **Complexidade de tempo O(L × C)** — cada célula é processada no
  máximo uma vez, com trabalho constante por célula.

---

## 📄 Licença

Este projeto está disponível sob a licença MIT. Sinta-se livre para
usar, estudar e adaptar.

---

<p align="center">Desenvolvido como exercício prático de estruturas de dados e teoria dos grafos.</p>
