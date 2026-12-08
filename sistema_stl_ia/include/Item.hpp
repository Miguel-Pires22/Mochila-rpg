#ifndef ITEM_HPP
#define ITEM_HPP

#include <string>

// Um tipo de item do jogo: nome e peso de UMA unidade.
// A quantidade nao fica aqui; ela vai ficar na classe Entrada (etapa 3).
class Item {
public:
    Item(const std::string& nome, int pesoGramas);

    std::string getNome() const;
    int getPesoGramas() const;

    // Quantas unidades deste item cabem numa entrada do inventario:
    // 1 se o item pesa 2 kg (2000 g) ou mais, senao 3.
    int maxPorEntrada() const;

private:
    std::string nome;
    int pesoGramas;   // peso em gramas (int) para as contas serem exatas
};

#endif
