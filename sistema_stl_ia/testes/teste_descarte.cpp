// Teste da etapa 6: descarte.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
// As posicoes vao de 0 a 4 (na tela serao 1 a 5).
#include <cassert>
#include <iostream>
#include "Inventario.hpp"

int main() {
    Item pocao("pocao", 500);
    Item espada("espada", 2000);
    Item pao("pao", 300);

    // Tirar 1 de 3 pocoes deixa 2.
    {
        Inventario inv;
        assert(inv.coletar(pocao, 3) == 3);
        assert(inv.descartar(0, 1));
        assert(inv.getEntrada(0).getItem().getNome() == "pocao");
        assert(inv.getEntrada(0).getQuantidade() == 2);
        assert(inv.pesoTotalGramas() == 1000);
    }

    // Tirar tudo deixa [()] na MESMA posicao (o descarte nao ordena).
    // Inventario: [pao][pocao x3][espada][()][()]
    {
        Inventario inv;
        assert(inv.coletar(espada, 1) == 1);
        assert(inv.coletar(pocao, 3) == 3);
        assert(inv.coletar(pao, 1) == 1);
        assert(inv.getEntrada(1).getItem().getNome() == "pocao");

        assert(inv.descartar(1, 3));
        assert(inv.getEntrada(0).getItem().getNome() == "pao");
        assert(inv.getEntrada(1).estaVazia());                     // o buraco
        assert(inv.getEntrada(2).getItem().getNome() == "espada"); // nao subiu
        assert(inv.entradasOcupadas() == 2);
        assert(inv.pesoTotalGramas() == 2300);
        assert(*inv.posicoesLivres().begin() == 1);  // primeiro buraco
    }

    // Casos recusados: devolvem false e nao mudam nada.
    {
        Inventario inv;
        assert(inv.coletar(pocao, 2) == 2);   // [pocao x2][()][()][()][()]

        assert(!inv.descartar(-1, 1));   // posicao nao existe
        assert(!inv.descartar(5, 1));    // posicao nao existe
        assert(!inv.descartar(1, 1));    // entrada vazia
        assert(!inv.descartar(0, 0));    // quantidade 0
        assert(!inv.descartar(0, -1));   // quantidade negativa
        assert(!inv.descartar(0, 3));    // mais do que tem

        assert(inv.getEntrada(0).getQuantidade() == 2);
        assert(inv.entradasOcupadas() == 1);
        assert(inv.pesoTotalGramas() == 1000);
    }

    // Descartar com o inventario vazio tambem e recusado.
    {
        Inventario inv;
        assert(!inv.descartar(0, 1));
        assert(inv.entradasOcupadas() == 0);
    }

    // Depois do buraco, uma nova coleta ocupa o buraco e reordena.
    {
        Inventario inv;
        assert(inv.coletar(espada, 1) == 1);
        assert(inv.coletar(pocao, 3) == 3);   // [pocao x3][espada][()]...
        assert(inv.descartar(0, 3));          // [()][espada][()]...
        assert(inv.getEntrada(0).estaVazia());
        assert(inv.getEntrada(1).getItem().getNome() == "espada");

        assert(inv.coletar(pao, 1) == 1);     // entra no buraco 0 e ordena
        assert(inv.getEntrada(0).getItem().getNome() == "pao");
        assert(inv.getEntrada(1).getItem().getNome() == "espada");
        assert(inv.getEntrada(2).estaVazia());
        assert(inv.entradasOcupadas() == 2);
    }

    std::cout << "teste_descarte: todos os testes passaram" << std::endl;
    return 0;
}
