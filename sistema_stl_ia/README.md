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

Escreva esta seção sem IA. Para cada container ou algoritmo da STL que o
sistema usa: em que classe ele está, o que guarda, e por que você escolheu
ele e não outro.

| Onde | O quê | Por quê |
| --- | --- | --- |
| | | |

## Como usei a IA

Escreva com as suas palavras:

- Modelo usado: Claude
  
- Um pedido que deu certo, e por que você acha que deu certo: A etapa 10 que rodou todos os testes, os quais deram certo.
  
- Um pedido que deu errado, o que veio errado e como você mudou o pedido: Ao pedir a implementação do sistema de peso à ia, ela utilizou apenas uma casa decimal na medida de kg. Assim, valores como 50 g  retornavam como 0.1 kg e não o valor correto, que no caso seria 0.05 kg. Dessa forma, pedi para a ia alterar os arquivos interface.cpp e .hpp, trocando o setprecision(1) por setprecision(2).
  
- Uma coisa que a IA sugeriu e você recusou, e por quê: Ela me propôs isso: se a pessoa digitar texto onde se espera um número, o programa pede o mesmo dado de novo. Recudei, pois faz mas sentido fazer o programa pedir o dado necessário, como: digite número
