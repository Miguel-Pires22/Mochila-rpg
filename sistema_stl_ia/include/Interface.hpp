#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include "Personagem.hpp"

// Tudo o que le do teclado (cin) ou escreve na tela (cout) fica aqui
// e no main.cpp. As classes do sistema nao usam cin nem cout.

// Mostra a "pergunta" e le um numero inteiro.
// Se a pessoa digitar algo que nao e numero (ex.: "abc" ou "3x"),
// avisa "Digite um numero." e pergunta de novo.
// Se a entrada acabar (fim do arquivo), devolve 0.
int lerInteiro(const std::string& pergunta);

// Mostra o nome e a tabela do inventario, no formato:
//   [pocao (0.50 kg) x3]    2/5 entradas
//   [espada (2.00 kg) x1]   3.50/10.00 kg
//   [()]
// Recebe Personagem& (sem const) porque getInventario() nao e const.
void mostrarInventario(Personagem& personagem);

#endif
