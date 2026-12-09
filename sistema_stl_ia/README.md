# Mochila-rpg

Atividade da Unidade 2 de Linguagem de Programação I. Leia `ENUNCIADO.md`
antes de começar.

Simulador de inventário de um jogo de rpg.

## Arquivos

```text
.
├── AGENTS.md       regras que a IA lê antes de cada pedido
├── DESCRICAO.md    a descrição do sistema, escrita por você
├── ENUNCIADO.md    a atividade
├── PLANO.md        o plano feito com a IA (criado na etapa 3)
├── README.md       este arquivo
├── exemplos/       arquivos de entrada para testar
├── include/        um .hpp por classe
└── src/            um .cpp por classe, mais a interface
```

## Compilar e executar

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
./sistema
```
Compilar e executar testes

g++ -std=c++11 -Wall -Wextra testes/teste_item.cpp src/Item.cpp -Iinclude -o teste_item
./teste_item

g++ -std=c++11 -Wall -Wextra testes/teste_catalogo.cpp src/Item.cpp src/Catalogo.cpp -Iinclude -o teste_catalogo
./teste_catalogo

g++ -std=c++11 -Wall -Wextra testes/teste_entrada.cpp src/Item.cpp src/Entrada.cpp -Iinclude -o teste_entrada
./teste_entrada

g++ -std=c++11 -Wall -Wextra testes/teste_inventario.cpp src/Item.cpp src/Entrada.cpp src/Inventario.cpp -Iinclude -o teste_inventario
./teste_inventario

g++ -std=c++11 -Wall -Wextra testes/teste_coleta.cpp src/Item.cpp src/Entrada.cpp src/Inventario.cpp -Iinclude -o teste_coleta
./teste_coleta

g++ -std=c++11 -Wall -Wextra testes/teste_descarte.cpp src/Item.cpp src/Entrada.cpp src/Inventario.cpp -Iinclude -o teste_descarte
./teste_descarte

g++ -std=c++11 -Wall -Wextra testes/teste_personagem.cpp src/Item.cpp src/Entrada.cpp src/Inventario.cpp src/Personagem.cpp -Iinclude -o teste_personagem
./teste_personagem

## Onde uso a STL

## Onde uso a STL

| Onde | O quê | Por quê |
| --- | --- | --- |
| `Catalogo` — `std::map<std::string, Item>` | Todos os itens do jogo: o **nome** é a chave e o `Item` (nome e peso) é o valor. | A busca é sempre pelo nome digitado, e o `find` do `map` faz isso direto. O `map` também guarda as chaves em ordem, então o catálogo aparece em **ordem alfabética** sem precisar ordenar. Com um `vector`, seria preciso percorrer a lista inteira para achar um item. |
| `Inventario` — `std::vector<Entrada>` | As **5 entradas** da mochila, cada uma com um item e a quantidade dele. As posições são os índices de 0 a 4. | O tamanho é fixo e o acesso pela posição (`entradas[posicao]`) é direto, que é exatamente o que o descarte precisa. Também é o container mais simples de ordenar com `std::sort`. |
| `Inventario::posicoesLivres()` — `std::set<int>` | Os índices das **entradas vazias**. | Guarda as posições **sem repetição e em ordem**: `*begin()` é o primeiro espaço livre, onde entra um item novo, e `size()` diz quantas entradas sobram. Ele é montado na hora a partir do `vector`, então nunca fica desatualizado. |
| `Inventario::ordenar()` — `std::sort` (`<algorithm>`) | Ordena as entradas depois de cada coleta. | Usa o `operator<` da `Entrada`: o item mais leve vem primeiro, o empate é decidido pela ordem alfabética e as entradas vazias ficam no fim. Assim não é preciso escrever um algoritmo de ordenação à mão. |
| `Catalogo::adicionar()` — `std::make_pair` (`<utility>`) | Monta o par (nome, item) para inserir no `map`. | `Item` não tem construtor sem parâmetros, então `itens[nome] = item` não compila. O `insert` com um par pronto resolve isso. |
| `mostrarCatalogo()` em `Interface.cpp` — `std::map::const_iterator` | Percorre o catálogo para mostrar os itens na tela. | Como o `map` já está ordenado pela chave, a lista sai em ordem alfabética **sem precisar ordenar**. |

> **Observação:** o `std::string`, usado em todas as classes para nomes, também faz parte da biblioteca padrão do C++.

## Como usei a IA

Escreva com as suas palavras:

- Modelo usado: Claude
  
- Um pedido que deu certo, e por que você acha que deu certo: A etapa 10 que rodou todos os testes, os quais deram certo.
  
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: Ao pedir a implementação do sistema de peso à ia, ela utilizou apenas uma casa decimal na medida de kg. Assim, valores como 50 g  retornavam como 0.1 kg e não o valor correto, que no caso seria 0.05 kg. Dessa forma, pedi para a ia alterar os arquivos interface.cpp e .hpp, trocando o setprecision(1) por setprecision(2).
  
- Uma coisa que a IA sugeriu e você recusou, e por quê: Ela me propôs isso: se a pessoa digitar texto onde se espera um número, o programa pede o mesmo dado de novo. Recudei, pois faz mas sentido fazer o programa pedir o dado necessário, como: digite número
