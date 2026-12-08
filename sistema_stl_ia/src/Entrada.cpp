#include "Entrada.hpp"

// Item nao tem construtor sem parametros, entao a entrada vazia
// guarda um item "sem nome e sem peso" so para ocupar o lugar.
Entrada::Entrada()
    : item("", 0), quantidade(0) {
}

Entrada::Entrada(const Item& item, int quantidade)
    : item(item), quantidade(quantidade) {
}

bool Entrada::estaVazia() const {
    return quantidade == 0;
}

const Item& Entrada::getItem() const {
    return item;
}

int Entrada::getQuantidade() const {
    return quantidade;
}

int Entrada::pesoTotalGramas() const {
    return item.getPesoGramas() * quantidade;
}

bool Entrada::temEspaco() const {
    return quantidade < item.maxPorEntrada();
}

bool Entrada::adicionarUm() {
    if (estaVazia() || !temEspaco()) {
        return false;
    }
    quantidade = quantidade + 1;
    return true;
}

bool Entrada::remover(int qtd) {
    if (qtd <= 0 || qtd > quantidade) {
        return false;
    }
    quantidade = quantidade - qtd;
    if (quantidade == 0) {
        // Volta a ser uma entrada vazia "limpa", igual a Entrada().
        *this = Entrada();
    }
    return true;
}

bool Entrada::operator<(const Entrada& outra) const {
    // Vazia nunca vem antes de ninguem (nem de outra vazia).
    if (estaVazia()) {
        return false;
    }
    // Esta tem item e a outra e vazia: esta vem antes.
    if (outra.estaVazia()) {
        return true;
    }
    // As duas tem item: compara o peso de uma unidade.
    if (item.getPesoGramas() != outra.item.getPesoGramas()) {
        return item.getPesoGramas() < outra.item.getPesoGramas();
    }
    // Mesmo peso: ordem alfabetica do nome.
    return item.getNome() < outra.item.getNome();
}
