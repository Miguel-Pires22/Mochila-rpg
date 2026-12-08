#ifndef CATALOGO_HPP
#define CATALOGO_HPP

#include <map>
#include <string>
#include "Item.hpp"

// Lista fixa dos itens que existem no jogo.
// Guarda nome -> Item num map: a busca e sempre pelo nome digitado,
// e percorrer o map ja da os nomes em ordem alfabetica.
class Catalogo {
public:
    // Preenche o map com os itens fixos.
    Catalogo();

    // Procura o item pelo nome exato (sem acento, minusculas).
    // Se achar, copia o item para "resultado" e devolve true.
    // Se nao achar, devolve false e nao mexe em "resultado".
    bool buscar(const std::string& nome, Item& resultado) const;

    // Todos os itens, para a interface listar o catalogo.
    const std::map<std::string, Item>& getItens() const;

private:
    std::map<std::string, Item> itens;

    // Coloca um item no map, usando o nome dele como chave.
    void adicionar(const Item& item);
};

#endif
