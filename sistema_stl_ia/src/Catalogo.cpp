#include "Catalogo.hpp"
#include <utility>   // std::make_pair

Catalogo::Catalogo() {
    // Pesos em gramas (1 kg = 1000 g).
    adicionar(Item("espada", 2000));
    adicionar(Item("escudo", 3000));
    adicionar(Item("arco", 1500));
    adicionar(Item("corda", 1000));
    adicionar(Item("pocao", 500));
    adicionar(Item("pao", 300));
    adicionar(Item("machado", 2500));
    adicionar(Item("elmo", 1500));
    adicionar(Item("tocha", 400));
    adicionar(Item("mapa", 100));
    adicionar(Item("flecha", 50));
}

void Catalogo::adicionar(const Item& item) {
    // Item nao tem construtor sem parametros, entao itens[nome] = item
    // nao compila. O insert recebe o par (chave, valor) pronto.
    itens.insert(std::make_pair(item.getNome(), item));
}

bool Catalogo::buscar(const std::string& nome, Item& resultado) const {
    std::map<std::string, Item>::const_iterator it = itens.find(nome);
    if (it == itens.end()) {
        return false;
    }
    resultado = it->second;
    return true;
}

const std::map<std::string, Item>& Catalogo::getItens() const {
    return itens;
}
