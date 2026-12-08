#ifndef INVENTARIO_HPP
#define INVENTARIO_HPP

#include <set>
#include <vector>
#include "Entrada.hpp"
#include "Item.hpp"

// A mochila do personagem: 5 entradas (linhas da tabela) e no maximo 10 kg.
// Aplica as regras de limite de entradas, de peso e de acumulo.
//
// As posicoes sao os indices do vector: 0 a 4.
// (Na tela elas vao aparecer como 1 a 5; quem converte e a interface.)
class Inventario {
public:
    static const int MAX_ENTRADAS = 5;
    static const int MAX_PESO_GRAMAS = 10000;   // 10 kg

    // Comeca com 5 entradas vazias.
    Inventario();

    // Tenta coletar "qtd" unidades de "item" e devolve quantas couberam.
    // ETAPA 4: coleta no maximo UMA unidade (devolve 0 ou 1).
    // Se qtd for 0 ou negativa, devolve 0 e nao muda nada.
    // A coleta de varias unidades e a ordenacao entram na etapa 5.
    int coletar(const Item& item, int qtd);

    // Soma do peso de todas as entradas.
    int pesoTotalGramas() const;

    // Quantas entradas tem algum item.
    int entradasOcupadas() const;

    // Posicoes vazias, em ordem e sem repeticao.
    // size() = quantas entradas sobram; *begin() = primeiro buraco.
    // E montado na hora a partir do vector, entao nunca fica desatualizado.
    std::set<int> posicoesLivres() const;

    // Entrada da posicao pedida. A posicao precisa estar entre 0 e 4.
    const Entrada& getEntrada(int posicao) const;

private:
    std::vector<Entrada> entradas;

    // Coloca UMA unidade de "item" na mochila, se couber.
    // Devolve true se coletou, false se bateu no limite de peso
    // ou de entradas. A etapa 5 vai chamar isto varias vezes.
    bool coletarUm(const Item& item);
};

#endif
