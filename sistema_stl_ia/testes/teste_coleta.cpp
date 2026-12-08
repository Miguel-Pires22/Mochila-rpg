// Teste da etapa 5: coleta de varias unidades, coleta parcial e ordenacao.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <cassert>
#include <iostream>
#include "Inventario.hpp"

// Conta quantas entradas de "nome" tem exatamente "qtd" unidades.
// Entradas do mesmo item tem o mesmo peso e o mesmo nome, entao o sort
// pode deixar elas em qualquer ordem entre si; por isso o teste conta
// em vez de olhar uma posicao fixa.
int contarEntradas(const Inventario& inv, const std::string& nome, int qtd) {
    int total = 0;
    for (int i = 0; i < Inventario::MAX_ENTRADAS; i++) {
        const Entrada& e = inv.getEntrada(i);
        if (!e.estaVazia() && e.getItem().getNome() == nome
            && e.getQuantidade() == qtd) {
            total = total + 1;
        }
    }
    return total;
}

int main() {
    Item pocao("pocao", 500);
    Item espada("espada", 2000);
    Item escudo("escudo", 3000);
    Item tocha("tocha", 400);
    Item pao("pao", 300);
    Item flecha("flecha", 50);

    // 2 pocoes + 2 pocoes = uma entrada de 3 e outra de 1.
    {
        Inventario inv;
        assert(inv.coletar(pocao, 2) == 2);
        assert(inv.getEntrada(0).getQuantidade() == 2);
        assert(inv.coletar(pocao, 2) == 2);
        assert(contarEntradas(inv, "pocao", 3) == 1);
        assert(contarEntradas(inv, "pocao", 1) == 1);
        assert(inv.entradasOcupadas() == 2);
        assert(inv.pesoTotalGramas() == 2000);
    }

    // 4/5 entradas e 9,8 kg (3 escudos + 2 tochas): 1 pocao nao entra.
    {
        Inventario inv;
        assert(inv.coletar(escudo, 3) == 3);
        assert(inv.coletar(tocha, 2) == 2);
        assert(inv.entradasOcupadas() == 4);
        assert(inv.pesoTotalGramas() == 9800);

        assert(inv.coletar(pocao, 1) == 0);
        assert(inv.entradasOcupadas() == 4);      // nada mudou
        assert(inv.pesoTotalGramas() == 9800);
    }

    // 10 pocoes num inventario vazio: 3 + 3 + 3 + 1 = 5 kg.
    {
        Inventario inv;
        assert(inv.coletar(pocao, 10) == 10);
        assert(contarEntradas(inv, "pocao", 3) == 3);
        assert(contarEntradas(inv, "pocao", 1) == 1);
        assert(inv.entradasOcupadas() == 4);
        assert(inv.pesoTotalGramas() == 5000);
        assert(inv.getEntrada(4).estaVazia());    // a vazia ficou no fim
    }

    // Coleta parcial por peso: 9 kg + 5 pocoes -> so 2 cabem (10 kg exatos).
    {
        Inventario inv;
        assert(inv.coletar(escudo, 3) == 3);
        assert(inv.coletar(pocao, 5) == 2);
        assert(inv.pesoTotalGramas() == Inventario::MAX_PESO_GRAMAS);
        assert(contarEntradas(inv, "pocao", 2) == 1);
    }

    // Coleta parcial por entradas: 6 espadas (1 por entrada) -> so 5 cabem.
    {
        Inventario inv;
        assert(inv.coletar(espada, 6) == 5);
        assert(inv.entradasOcupadas() == Inventario::MAX_ENTRADAS);
        assert(inv.pesoTotalGramas() == 10000);
    }

    // Ordem final: do mais leve para o mais pesado, vazia no fim.
    {
        Inventario inv;
        assert(inv.coletar(espada, 1) == 1);
        assert(inv.coletar(pocao, 2) == 2);
        assert(inv.coletar(pao, 1) == 1);
        assert(inv.coletar(flecha, 3) == 3);
        assert(inv.getEntrada(0).getItem().getNome() == "flecha");   // 0,05 kg
        assert(inv.getEntrada(1).getItem().getNome() == "pao");      // 0,3 kg
        assert(inv.getEntrada(2).getItem().getNome() == "pocao");    // 0,5 kg
        assert(inv.getEntrada(3).getItem().getNome() == "espada");   // 2 kg
        assert(inv.getEntrada(4).estaVazia());
    }

    std::cout << "teste_coleta: todos os testes passaram" << std::endl;
    return 0;
}
