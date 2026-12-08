#ifndef ENTRADA_HPP
#define ENTRADA_HPP

#include "Item.hpp"

// Uma linha da tabela do inventario: qual item e quantas unidades dele.
// Quantidade 0 quer dizer entrada vazia, mostrada como [()].
class Entrada {
public:
    // Entrada vazia (quantidade 0).
    Entrada();

    // Entrada com "quantidade" unidades de "item".
    Entrada(const Item& item, int quantidade);

    bool estaVazia() const;
    const Item& getItem() const;
    int getQuantidade() const;

    // Peso da entrada inteira: peso de uma unidade x quantidade.
    int pesoTotalGramas() const;

    // true se ainda cabe mais uma unidade nesta entrada
    // (quantidade menor que item.maxPorEntrada()).
    bool temEspaco() const;

    // Soma 1 unidade. Devolve false (e nao muda nada) se a entrada
    // estiver vazia ou ja estiver cheia.
    bool adicionarUm();

    // Tira "qtd" unidades. Devolve false (e nao muda nada) se qtd for
    // 0, negativa ou maior que a quantidade. Se tirar tudo, a entrada
    // fica vazia.
    bool remover(int qtd);

    // Ordem usada pelo sort do inventario:
    // 1) entradas vazias vao para o fim;
    // 2) peso de UMA unidade do item, do menor para o maior;
    // 3) empate de peso: ordem alfabetica do nome.
    bool operator<(const Entrada& outra) const;

private:
    Item item;
    int quantidade;
};

#endif
