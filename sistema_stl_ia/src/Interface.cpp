#include "Interface.hpp"
#include <iomanip>    // std::setw, std::setprecision, std::fixed
#include <iostream>
#include <sstream>    // std::istringstream, std::ostringstream

// Converte gramas em texto com kg e duas casas decimais:
// 3500 -> "3.50", 50 -> "0.05".
// Duas casas porque a flecha pesa 50 g; com uma casa ela viraria "0.1".
// E "static": so e usada dentro deste arquivo.
static std::string formatarKg(int gramas) {
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(2) << gramas / 1000.0;
    return texto.str();
}

// Texto de uma linha da tabela: "[pocao (0.50 kg) x3]" ou "[()]".
static std::string formatarEntrada(const Entrada& entrada) {
    if (entrada.estaVazia()) {
        return "[()]";
    }
    std::ostringstream texto;
    texto << "[" << entrada.getItem().getNome()
          << " (" << formatarKg(entrada.getItem().getPesoGramas()) << " kg)"
          << " x" << entrada.getQuantidade() << "]";
    return texto.str();
}

int lerInteiro(const std::string& pergunta) {
    std::string linha;
    while (true) {
        std::cout << pergunta;
        if (!std::getline(std::cin, linha)) {
            return 0;   // acabou a entrada: nao da para perguntar de novo
        }
        // Le a linha inteira e tenta tirar um int dela.
        // "12" -> ok; "abc" -> falha; "3x" -> sobra o "x", entao falha.
        std::istringstream leitor(linha);
        int numero;
        std::string sobra;
        if (leitor >> numero && !(leitor >> sobra)) {
            return numero;
        }
        std::cout << "Digite um numero." << std::endl;
    }
}

void mostrarInventario(Personagem& personagem) {
    Inventario& inventario = personagem.getInventario();

    std::cout << std::endl;
    std::cout << "NOME: " << personagem.getNome() << std::endl;
    std::cout << std::endl;
    std::cout << "INVENTARIO:" << std::endl;

    for (int i = 0; i < Inventario::MAX_ENTRADAS; i++) {
        std::string linha = formatarEntrada(inventario.getEntrada(i));

        // O resumo fica ao lado das duas primeiras linhas.
        // setw(24) com left completa a linha com espacos ate 24 letras,
        // para o resumo ficar alinhado.
        if (i == 0) {
            std::cout << std::left << std::setw(24) << linha
                      << inventario.entradasOcupadas() << "/"
                      << Inventario::MAX_ENTRADAS << " entradas";
        } else if (i == 1) {
            std::cout << std::left << std::setw(24) << linha
                      << formatarKg(inventario.pesoTotalGramas()) << "/"
                      << formatarKg(Inventario::MAX_PESO_GRAMAS) << " kg";
        } else {
            std::cout << linha;
        }
        std::cout << std::endl;
    }
}
