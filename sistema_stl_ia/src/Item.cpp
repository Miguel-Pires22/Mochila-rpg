#include "Item.hpp"

Item::Item(const std::string& nome, int pesoGramas)
    : nome(nome), pesoGramas(pesoGramas) {
}

std::string Item::getNome() const {
    return nome;
}

int Item::getPesoGramas() const {
    return pesoGramas;
}

int Item::maxPorEntrada() const {
    if (pesoGramas >= 2000) {
        return 1;
    }
    return 3;
}
