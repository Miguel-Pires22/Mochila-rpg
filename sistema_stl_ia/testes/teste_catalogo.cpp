// Teste da etapa 2: classe Catalogo (map).
// Se uma condicao do assert for falsa, o programa para e mostra a linha.
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include "Catalogo.hpp"

int main() {
    Catalogo catalogo;
    Item achado("", 0);   // vai receber o item encontrado

    // Item que existe: devolve true e copia o item.
    assert(catalogo.buscar("pocao", achado) == true);
    assert(achado.getNome() == "pocao");
    assert(achado.getPesoGramas() == 500);

    // Item que nao existe: devolve false e nao mexe em "achado".
    assert(catalogo.buscar("dragao", achado) == false);
    assert(achado.getNome() == "pocao");

    // O nome tem que ser igual: com maiuscula nao acha.
    assert(catalogo.buscar("Pocao", achado) == false);

    // 6 itens do plano + 5 novos.
    const std::map<std::string, Item>& itens = catalogo.getItens();
    assert(itens.size() == 11);

    // Percorrer o map da os nomes em ordem alfabetica.
    std::map<std::string, Item>::const_iterator it = itens.begin();
    assert(it->first == "arco");
    std::string anterior = "";
    for (it = itens.begin(); it != itens.end(); ++it) {
        assert(anterior < it->first);
        // A chave e o nome guardado no Item sao iguais.
        assert(it->first == it->second.getNome());
        anterior = it->first;
    }
    assert(anterior == "tocha");

    std::cout << "teste_catalogo: todos os testes passaram" << std::endl;
    return 0;
}
