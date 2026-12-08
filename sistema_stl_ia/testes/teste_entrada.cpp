// Teste da etapa 3: classe Entrada e operator<.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <algorithm>   // std::sort
#include <cassert>
#include <iostream>
#include <vector>
#include "Entrada.hpp"

int main() {
    Item pocao("pocao", 500);
    Item espada("espada", 2000);
    Item pao("pao", 300);

    // Entrada vazia.
    Entrada vazia;
    assert(vazia.estaVazia());
    assert(vazia.getQuantidade() == 0);
    assert(vazia.pesoTotalGramas() == 0);
    assert(vazia.adicionarUm() == false);   // nao da para somar em vazia
    assert(vazia.remover(1) == false);      // nem tirar dela

    // Somar ate 3 pocoes: temEspaco() vira false.
    Entrada pocoes(pocao, 1);
    assert(!pocoes.estaVazia());
    assert(pocoes.getItem().getNome() == "pocao");
    assert(pocoes.temEspaco());
    assert(pocoes.adicionarUm());           // 2
    assert(pocoes.temEspaco());
    assert(pocoes.adicionarUm());           // 3
    assert(pocoes.getQuantidade() == 3);
    assert(pocoes.temEspaco() == false);
    assert(pocoes.adicionarUm() == false);  // a quarta nao entra
    assert(pocoes.getQuantidade() == 3);
    assert(pocoes.pesoTotalGramas() == 1500);

    // Espada (2 kg) com 1 ja esta sem espaco.
    Entrada espadas(espada, 1);
    assert(espadas.temEspaco() == false);
    assert(espadas.adicionarUm() == false);
    assert(espadas.pesoTotalGramas() == 2000);

    // Remover: mais do que tem, 0 ou negativo devolve false e nao muda nada.
    assert(pocoes.remover(4) == false);
    assert(pocoes.remover(0) == false);
    assert(pocoes.remover(-1) == false);
    assert(pocoes.getQuantidade() == 3);

    // Remover parte e depois o resto: a entrada fica vazia.
    assert(pocoes.remover(1));
    assert(pocoes.getQuantidade() == 2);
    assert(pocoes.temEspaco());
    assert(pocoes.remover(2));
    assert(pocoes.estaVazia());

    // sort com operator<: vector desordenado, com uma vazia no meio.
    std::vector<Entrada> entradas;
    entradas.push_back(Entrada(espada, 1));
    entradas.push_back(Entrada());
    entradas.push_back(Entrada(pocao, 3));
    entradas.push_back(Entrada(pao, 2));

    std::sort(entradas.begin(), entradas.end());

    // Esperado: [pao][pocao][espada][()]
    assert(entradas[0].getItem().getNome() == "pao");
    assert(entradas[1].getItem().getNome() == "pocao");
    assert(entradas[2].getItem().getNome() == "espada");
    assert(entradas[3].estaVazia());

    // Empate de peso: ordem alfabetica (arco e elmo pesam 1,5 kg).
    Entrada elmo(Item("elmo", 1500), 1);
    Entrada arco(Item("arco", 1500), 1);
    assert(arco < elmo);
    assert(!(elmo < arco));

    // Vazia contra vazia: nenhuma vem antes da outra.
    assert(!(Entrada() < Entrada()));

    std::cout << "teste_entrada: todos os testes passaram" << std::endl;
    return 0;
}
