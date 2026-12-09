#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include "Catalogo.hpp"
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

// Lista os itens do catalogo (em ordem alfabetica, pelo map), com o peso:
//   arco (1.50 kg, ate 3 por entrada)
void mostrarCatalogo(const Catalogo& catalogo);

// Opcao 1 do menu: mostra o catalogo, pede o nome do item e a quantidade,
// coleta e explica se a coleta foi recusada ou parcial (por peso ou por
// entradas). Se alguma regra for quebrada, mostra o motivo e volta ao menu.
void menuColetar(Personagem& personagem, const Catalogo& catalogo);

// Opcao 2 do menu: pede o numero da entrada (1 a 5) e a quantidade,
// e descarta. Se alguma regra for quebrada, mostra o motivo e volta ao menu.
void menuDescartar(Personagem& personagem);

// Repete o menu 1-Coletar, 2-Descartar, 3-Ver inventario, 0-Sair
// ate a pessoa escolher 0. A tabela aparece depois de cada acao.
void executarMenu(Personagem& personagem, const Catalogo& catalogo);

#endif
