// Teste da etapa 1: classe Item.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <cassert>
#include <iostream>
#include "Item.hpp"

int main() {
    Item espada("espada", 2000);
    Item pocao("pocao", 500);
    Item exato("pedra", 2000);   // exatamente 2 kg: deve ser 1 por entrada
    Item quase("bigorna", 1999); // um grama a menos: ainda acumula 3

    assert(espada.getNome() == "espada");
    assert(espada.getPesoGramas() == 2000);
    assert(pocao.getNome() == "pocao");
    assert(pocao.getPesoGramas() == 500);

    assert(espada.maxPorEntrada() == 1);
    assert(pocao.maxPorEntrada() == 3);
    assert(exato.maxPorEntrada() == 1);
    assert(quase.maxPorEntrada() == 3);

    std::cout << "teste_item: todos os testes passaram" << std::endl;
    return 0;
}
