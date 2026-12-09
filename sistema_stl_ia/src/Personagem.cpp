#include "Personagem.hpp"

// O inventario nao aparece na lista abaixo, entao o C++ usa o
// construtor sem parametros dele: Inventario() -> 5 entradas vazias.
Personagem::Personagem(const std::string& nome)
    : nome(nome) {
}

std::string Personagem::getNome() const {
    return nome;
}

Inventario& Personagem::getInventario() {
    return inventario;
}
