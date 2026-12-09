#include <iostream>
#include <string>
#include "Interface.hpp"
#include "Personagem.hpp"

// Etapa 8: pede o nome do personagem e mostra o inventario vazio.
// O menu (coletar, descartar, ver, sair) entra na etapa 9.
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
    mostrarInventario(personagem);
    return 0;
}
