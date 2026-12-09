#include "Interface.hpp"
#include <iomanip>    // std::setw, std::setprecision, std::fixed
#include <iostream>
#include <map>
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

// Mensagem padrao de erro: o motivo e a volta ao menu.
// Ex.: "Erro: inventario cheio; volta ao menu."
static void mostrarErro(const std::string& motivo) {
    std::cout << "Erro: " << motivo << "; volta ao menu." << std::endl;
}

void mostrarCatalogo(const Catalogo& catalogo) {
    std::cout << std::endl;
    std::cout << "CATALOGO:" << std::endl;
    // Percorrer o map ja da os nomes em ordem alfabetica.
    const std::map<std::string, Item>& itens = catalogo.getItens();
    std::map<std::string, Item>::const_iterator it;
    for (it = itens.begin(); it != itens.end(); ++it) {
        const Item& item = it->second;
        std::cout << "  " << item.getNome()
                  << " (" << formatarKg(item.getPesoGramas()) << " kg, ate "
                  << item.maxPorEntrada() << " por entrada)" << std::endl;
    }
}

void menuColetar(Personagem& personagem, const Catalogo& catalogo) {
    Inventario& inventario = personagem.getInventario();

    mostrarCatalogo(catalogo);
    std::cout << "Nome do item (igual ao catalogo): ";
    std::string nome;
    if (!std::getline(std::cin, nome)) {
        return;   // acabou a entrada
    }

    Item item("", 0);
    if (!catalogo.buscar(nome, item)) {
        mostrarErro("o item \"" + nome + "\" nao existe no catalogo");
        return;
    }

    int qtd = lerInteiro("Quantidade: ");
    if (qtd <= 0) {
        mostrarErro("a quantidade precisa ser maior que 0");
        return;
    }

    int coletadas = inventario.coletar(item, qtd);
    if (coletadas == qtd) {
        std::cout << "Coletou " << coletadas << " " << nome << "." << std::endl;
        return;
    }

    // Nao coube tudo. O coletar para na primeira unidade que nao coube,
    // entao basta ver qual limite a PROXIMA unidade quebraria.
    std::string motivo;
    if (inventario.pesoTotalGramas() + item.getPesoGramas()
            > Inventario::MAX_PESO_GRAMAS) {
        motivo = "peso maximo de " + formatarKg(Inventario::MAX_PESO_GRAMAS)
                 + " kg atingido";
    } else {
        motivo = "inventario cheio (sem entrada livre para " + nome + ")";
    }

    if (coletadas == 0) {
        mostrarErro("coleta recusada, " + motivo);
    } else {
        std::cout << "Coleta parcial: coletou " << coletadas << " de " << qtd
                  << " " << nome << "; " << motivo << "." << std::endl;
    }
}

void menuDescartar(Personagem& personagem) {
    Inventario& inventario = personagem.getInventario();

    if (inventario.entradasOcupadas() == 0) {
        mostrarErro("inventario vazio, nada para descartar");
        return;
    }

    // Na tela as entradas vao de 1 a 5; no vector, de 0 a 4.
    int numero = lerInteiro("Numero da entrada (1 a 5): ");
    if (numero < 1 || numero > Inventario::MAX_ENTRADAS) {
        mostrarErro("a entrada precisa estar entre 1 e 5");
        return;
    }
    int posicao = numero - 1;

    const Entrada& entrada = inventario.getEntrada(posicao);
    if (entrada.estaVazia()) {
        mostrarErro("a entrada esta vazia");
        return;
    }

    // Guarda nome e quantidade antes: depois do descarte a entrada muda.
    std::string nome = entrada.getItem().getNome();
    int quantidade = entrada.getQuantidade();

    std::ostringstream pergunta;
    pergunta << "Quantidade a descartar (1 a " << quantidade << "): ";
    int qtd = lerInteiro(pergunta.str());
    if (qtd <= 0) {
        mostrarErro("a quantidade precisa ser maior que 0");
        return;
    }
    if (qtd > quantidade) {
        std::ostringstream motivo;
        motivo << "a entrada so tem " << quantidade << " " << nome;
        mostrarErro(motivo.str());
        return;
    }

    if (inventario.descartar(posicao, qtd)) {
        std::cout << "Descartou " << qtd << " " << nome << "." << std::endl;
    }
}

void executarMenu(Personagem& personagem, const Catalogo& catalogo) {
    while (true) {
        std::cout << std::endl;
        std::cout << "1-Coletar  2-Descartar  3-Ver inventario  0-Sair"
                  << std::endl;
        // No fim da entrada, lerInteiro devolve 0: o programa sai.
        int opcao = lerInteiro("Opcao: ");

        if (opcao == 0) {
            std::cout << "Ate mais, " << personagem.getNome() << "!"
                      << std::endl;
            return;
        } else if (opcao == 1) {
            menuColetar(personagem, catalogo);
        } else if (opcao == 2) {
            menuDescartar(personagem);
        } else if (opcao == 3) {
            // so mostra a tabela, logo abaixo
        } else {
            mostrarErro("opcao invalida, escolha 0, 1, 2 ou 3");
            continue;   // opcao invalida nao e uma acao: sem tabela
        }

        mostrarInventario(personagem);
    }
}
