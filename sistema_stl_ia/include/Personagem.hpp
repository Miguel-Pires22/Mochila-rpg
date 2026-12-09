#ifndef PERSONAGEM_HPP
#define PERSONAGEM_HPP

#include <string>
#include "Inventario.hpp"

// O personagem do jogo: um nome e a mochila (Inventario) dele.
// O Inventario fica guardado direto aqui dentro (sem new): quando o
// Personagem e criado, o Inventario dele nasce junto, com 5 entradas vazias.
class Personagem {
public:
    Personagem(const std::string& nome);

    std::string getNome() const;

    // Devolve uma referencia (&) para o inventario do personagem.
    // Assim, quem chama mexe NO PROPRIO inventario, e nao numa copia:
    //   p.getInventario().coletar(pocao, 3);   // fica guardado no p
    Inventario& getInventario();

private:
    std::string nome;
    Inventario inventario;
};

#endif
