// Teste da etapa 7: Personagem.
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <cassert>
#include <iostream>
#include "Personagem.hpp"

int main() {
    // O nome volta igual ao que foi passado.
    {
        Personagem p("Aragorn");
        assert(p.getNome() == "Aragorn");
    }

    // O inventario comeca vazio: 0/5 entradas e 0 kg.
    {
        Personagem p("Aragorn");
        assert(p.getInventario().entradasOcupadas() == 0);
        assert(p.getInventario().posicoesLivres().size() == 5);
        assert(p.getInventario().pesoTotalGramas() == 0);
    }

    std::cout << "teste_personagem: todos os testes passaram" << std::endl;
    return 0;
}
