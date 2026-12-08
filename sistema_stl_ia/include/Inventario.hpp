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
    // Coleta uma unidade por vez e para na primeira que nao couber
    // (por peso ou por entradas): se so couber parte, coleta essa parte.
    // No fim, ordena as entradas por peso (vazias vao para o fim).
    // Se qtd for 0 ou negativa, devolve 0 e nao muda nada.
    int coletar(const Item& item, int qtd);

    // Tira "qtd" unidades da entrada da "posicao" (0 a 4).
    // Devolve false (e nao muda nada) se a posicao nao existir, se a
    // entrada estiver vazia, ou se qtd for 0, negativa ou maior que a
    // quantidade da entrada. Se tirar tudo, a entrada vira [()] e fica
    // NA MESMA POSICAO: o descarte nao ordena. O buraco so e ocupado
    // (e a lista reordenada) na proxima coleta.
    bool descartar(int posicao, int qtd);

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
    // ou de entradas. O coletar chama isto uma vez por unidade.
    bool coletarUm(const Item& item);

    // Ordena as entradas com std::sort, usando Entrada::operator<:
    // do item mais leve para o mais pesado, vazias no fim.
    // E privado para so acontecer depois de uma coleta; assim o
    // buraco deixado por um descarte fica no lugar ate a proxima coleta.
    void ordenar();
};

#endif
