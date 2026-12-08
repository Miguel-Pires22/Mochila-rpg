// Teste da etapa 4: classe Inventario, coleta de UMA unidade.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <cassert>
#include <iostream>
#include <set>
#include "Inventario.hpp"

int main() {
    Item pocao("pocao", 500);
    Item espada("espada", 2000);
    Item escudo("escudo", 3000);
    Item corda("corda", 1000);
    Item pao("pao", 300);
    Item mapa("mapa", 100);
    Item tocha("tocha", 400);
    Item flecha("flecha", 50);

    // Inventario novo: vazio, 0 kg, 5 posicoes livres (0 a 4).
    {
        Inventario inv;
        assert(inv.entradasOcupadas() == 0);
        assert(inv.pesoTotalGramas() == 0);
        std::set<int> livres = inv.posicoesLivres();
        assert(livres.size() == 5);
        assert(*livres.begin() == 0);
        for (int i = 0; i < Inventario::MAX_ENTRADAS; i++) {
            assert(inv.getEntrada(i).estaVazia());
        }

        // Quantidade 0 ou negativa: nao coleta nada.
        assert(inv.coletar(pocao, 0) == 0);
        assert(inv.coletar(pocao, -2) == 0);
        assert(inv.entradasOcupadas() == 0);
    }

    // 4 pocoes viram uma entrada com 3 e outra com 1.
    {
        Inventario inv;
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.getEntrada(0).getItem().getNome() == "pocao");
        assert(inv.getEntrada(0).getQuantidade() == 3);
        assert(inv.getEntrada(1).getItem().getNome() == "pocao");
        assert(inv.getEntrada(1).getQuantidade() == 1);
        assert(inv.entradasOcupadas() == 2);
        assert(inv.pesoTotalGramas() == 2000);

        // Sobram as posicoes 2, 3 e 4; o primeiro buraco e a 2.
        std::set<int> livres = inv.posicoesLivres();
        assert(livres.size() == 3);
        assert(*livres.begin() == 2);
    }

    // Duas espadas (2 kg) ficam em duas entradas.
    {
        Inventario inv;
        assert(inv.coletar(espada, 1) == 1);
        assert(inv.coletar(espada, 1) == 1);
        assert(inv.getEntrada(0).getQuantidade() == 1);
        assert(inv.getEntrada(1).getQuantidade() == 1);
        assert(inv.getEntrada(1).getItem().getNome() == "espada");
        assert(inv.entradasOcupadas() == 2);
        assert(inv.pesoTotalGramas() == 4000);
    }

    // Peso no limite: 3 escudos + 1 corda = 10 kg exatos.
    // Ainda sobra 1 entrada, mas nem um pao (0,3 kg) entra.
    {
        Inventario inv;
        assert(inv.coletar(escudo, 1) == 1);
        assert(inv.coletar(escudo, 1) == 1);
        assert(inv.coletar(escudo, 1) == 1);
        assert(inv.coletar(corda, 1) == 1);
        assert(inv.pesoTotalGramas() == Inventario::MAX_PESO_GRAMAS);
        assert(inv.entradasOcupadas() == 4);

        assert(inv.coletar(pao, 1) == 0);
        assert(inv.pesoTotalGramas() == 10000);   // nada mudou
        assert(inv.entradasOcupadas() == 4);
        assert(inv.getEntrada(4).estaVazia());
    }

    // 5 entradas cheias (so 1,35 kg): item novo nao entra.
    {
        Inventario inv;
        assert(inv.coletar(pao, 1) == 1);
        assert(inv.coletar(mapa, 1) == 1);
        assert(inv.coletar(tocha, 1) == 1);
        assert(inv.coletar(flecha, 1) == 1);
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.entradasOcupadas() == Inventario::MAX_ENTRADAS);
        assert(inv.posicoesLivres().empty());
        assert(inv.pesoTotalGramas() == 1350);

        assert(inv.coletar(corda, 1) == 0);
        assert(inv.pesoTotalGramas() == 1350);   // nada mudou

        // Mas um item que ja tem entrada com espaco ainda acumula.
        assert(inv.coletar(pocao, 1) == 1);
        assert(inv.getEntrada(4).getQuantidade() == 2);
    }

    std::cout << "teste_inventario: todos os testes passaram" << std::endl;
    return 0;
}
