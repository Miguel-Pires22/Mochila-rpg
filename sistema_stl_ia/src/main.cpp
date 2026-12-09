#include <iostream>
#include <string>
#include "Catalogo.hpp"
#include "Interface.hpp"
#include "Personagem.hpp"

// Pede o nome do personagem, mostra o inventario vazio e abre o menu.
int main() {
    std::string nome;
    while (nome.empty()) {
        std::cout << "Nome do personagem: ";
        if (!std::getline(std::cin, nome)) {
            return 0;   // acabou a entrada antes de vir um nome
        }
        if (nome.empty()) {
            std::cout << "Nome vazio; digite um nome." << std::endl;
        }
    }

    Personagem personagem(nome);
    Catalogo catalogo;
    mostrarInventario(personagem);
    executarMenu(personagem, catalogo);
    return 0;
}
