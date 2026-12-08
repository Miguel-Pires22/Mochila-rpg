#include "Inventario.hpp"

// As constantes ja tem valor no .hpp; aqui so ficam "definidas",
// para o C++11 aceitar usar elas em qualquer lugar do programa.
const int Inventario::MAX_ENTRADAS;
const int Inventario::MAX_PESO_GRAMAS;

// vector com MAX_ENTRADAS copias de Entrada() (todas vazias).
Inventario::Inventario()
    : entradas(MAX_ENTRADAS, Entrada()) {
}

int Inventario::coletar(const Item& item, int qtd) {
    if (qtd <= 0) {
        return 0;
    }
    // Etapa 4: so uma unidade.
    if (coletarUm(item)) {
        return 1;
    }
    return 0;
}

bool Inventario::coletarUm(const Item& item) {
    // 1) Limite de peso: a mochila nao pode passar de 10 kg.
    if (pesoTotalGramas() + item.getPesoGramas() > MAX_PESO_GRAMAS) {
        return false;
    }

    // 2) Ja existe uma entrada do mesmo item com espaco? Soma 1 nela.
    for (int i = 0; i < MAX_ENTRADAS; i++) {
        if (!entradas[i].estaVazia()
            && entradas[i].getItem().getNome() == item.getNome()
            && entradas[i].temEspaco()) {
            entradas[i].adicionarUm();
            return true;
        }
    }

    // 3) Senao, abre uma entrada nova no primeiro buraco.
    std::set<int> livres = posicoesLivres();
    if (livres.empty()) {
        return false;   // as 5 entradas estao ocupadas
    }
    int posicao = *livres.begin();
    entradas[posicao] = Entrada(item, 1);
    return true;
}

int Inventario::pesoTotalGramas() const {
    int total = 0;
    for (int i = 0; i < MAX_ENTRADAS; i++) {
        total = total + entradas[i].pesoTotalGramas();
    }
    return total;
}

int Inventario::entradasOcupadas() const {
    return MAX_ENTRADAS - static_cast<int>(posicoesLivres().size());
}

std::set<int> Inventario::posicoesLivres() const {
    std::set<int> livres;
    for (int i = 0; i < MAX_ENTRADAS; i++) {
        if (entradas[i].estaVazia()) {
            livres.insert(i);
        }
    }
    return livres;
}

const Entrada& Inventario::getEntrada(int posicao) const {
    return entradas[posicao];
}
