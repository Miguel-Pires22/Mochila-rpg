# Plano de implementação — Mochila-rpg

Plano feito a partir do `DESCRICAO.md` e do `AGENTS.md`. Nenhum código foi
escrito ainda. Leia, discuta e corrija antes da etapa 1.

---

## 0. Pontos que precisam da sua decisão

A descrição tem algumas respostas que se contradizem ou ficaram em aberto.
Para cada uma eu escrevi a opção **mais simples** e usei ela no plano. Se
discordar de alguma, me diga e eu ajusto o plano antes de começar.

1. **Ordem por peso x buraco no descarte.** Você pediu as entradas em ordem de
   peso e também que, no descarte, fique um buraco `[()]`. Se a lista for
   sempre reordenada, o buraco some na hora.
   *Proposta:* reordenar **só depois de uma coleta**. No descarte, o buraco
   fica onde estava. Na coleta seguinte, os itens ocupam os buracos e tudo é
   reordenado por peso, com as entradas vazias no fim.
   R: Aplique a proposta.
2. **Ordenar pelo peso de quê?** Do item (0,5 kg da poção) ou da entrada
   inteira (1,5 kg para 3 poções)? O exemplo da descrição mostra a espada
   (2 kg) antes da poção, o que não bate com nenhuma das duas.
   *Proposta:* peso **unitário do item**, do menor para o maior. Assim, duas
   entradas de poção ficam juntas. Empate: ordem alfabética do nome.
   R: Aplique a proposta.
3. **Onde fica a quantidade.** *Proposta:* fora do `Item`, numa classe
   `Entrada` (item + quantidade). A poção é sempre a mesma poção, mas cada
   entrada tem uma quantidade diferente. Explicação na seção 1.
   R: Aplique a proposta.
4. **Limites fixos.** *Proposta:* 5 entradas, 10 kg e 3 por entrada são
   constantes da classe `Inventario`.
   R: Aplique a proposta.
5. **Erros.** *Proposta:* se a pessoa digitar texto onde se espera um número,
   o programa pede **o mesmo dado de novo**.
   R: Faça o programa pedir o dado necessário, como: digite número
   Se uma regra for quebrada (item que não existe, entrada vazia, inventário cheio), mostra a mensagem e
   **volta ao menu**.
   R: Aplique a proposta, porém, também dê uma justificativa dependendo do motivo breve como: inventário cheio ; volta ao menu.
6. **Nomes.** *Proposta:* o nome tem que ser igual ao do catálogo, que é
   mostrado antes de perguntar. `Pocao` com maiúscula não é encontrado.
   R: Aplique a proposta.
7. **Formato da tabela.** *Proposta:* `[pocao (0.5 kg) x3]`, peso com uma casa
   decimal, e `[()]` para entrada vazia. O resumo fica ao lado, como no seu
   exemplo: `2/5 entradas`, `3.5/10.0 kg`.
   R: Aplique a proposta.
8. **Catálogo.** Você não listou os itens. *Proposta:* espada 2,0 kg,
   escudo 3,0 kg, arco 1,5 kg, corda 1,0 kg, pocao 0,5 kg e pao 0,3 kg. Troque
   à vontade.
   R: Aplique a proposta, mas adicione mais 5 itens ao seu critério.

---

## 1. Classes

Cinco classes. As três do enunciado (`Item`, `Personagem`, `Inventario`) e mais
duas que resolvem problemas da sua descrição.

| Classe | O que guarda | Responsabilidade |
| --- | --- | --- |
| `Item` | `nome` (string), `pesoGramas` (int) | Descreve um tipo de item. Sabe quantos cabem numa entrada (1 se pesar 2 kg ou mais, senão 3). |
| `Catalogo` | `map<string, Item>` | Lista fixa dos itens que existem. Busca pelo nome. |
| `Entrada` | um `Item` e `quantidade` (int, 0 = vazia) | Uma linha da tabela. Soma, tira, calcula o peso total e define `operator<` para a ordenação. |
| `Inventario` | `vector<Entrada>` com 5 posições | Aplica as regras: limite de entradas, de peso e de acúmulo. Coleta, descarta, ordena. |
| `Personagem` | `nome` (string) e um `Inventario` | Junta o nome ao inventário. |

A interface (menu, `cin`, `cout`) fica fora das classes, em
`Interface.hpp/.cpp` e `main.cpp`.

### Por que `Entrada` separada de `Item`

Com a quantidade dentro do `Item`, o catálogo teria uma "poção com
quantidade". Mas quantidade de quê? Separando, cada classe guarda uma coisa só:

```cpp
Item pocao("pocao", 500);      // o que é: nome e peso
Entrada e(pocao, 3);            // quanto tem nesta linha: 3
e.pesoTotalGramas();            // 1500
```

### Por que peso em gramas (`int`)

Com `double`, somar 0.1 dez vezes dá 0.9999999…, e a comparação com 10 kg pode
falhar por pouco. Com `int` em gramas a conta é exata (10 kg = 10000). A
conversão para kg só acontece na tela.

---

## 2. Containers e algoritmos da STL

| Onde | Container | O que guarda | Por quê |
| --- | --- | --- | --- |
| `Catalogo` | `map<string, Item>` | nome → item | A busca é sempre pelo nome que a pessoa digita. O `map` acha direto pela chave, e percorrê-lo já dá os nomes em ordem alfabética, o que serve para mostrar o catálogo. Um `vector` obrigaria a procurar item por item. **(requisito: map)** |
| `Inventario` | `vector<Entrada>` de tamanho 5 | as 5 linhas da tabela | O tamanho é fixo e o descarte é pela **posição** ("entrada 3"). O `vector` acessa `entradas[2]` direto. O buraco é uma `Entrada` com quantidade 0, então a posição não muda. |
| `Inventario::posicoesLivres()` | `set<int>` | posições vazias | Devolve as posições livres já em ordem e sem repetição. `livres.size()` diz quantas entradas sobram e `*livres.begin()` é o primeiro buraco, que é onde entra um item novo. É montado na hora a partir do `vector`, então nunca fica desatualizado. **(requisito: set)** |
| `Inventario::ordenar()` | `sort` com `Entrada::operator<` | — | Ordena as entradas por peso do item. As vazias vão para o fim. **(requisito: sort com operator< numa classe sua)** |

Exemplo do `set` que eu usaria:

```cpp
std::set<int> livres;   // inventário: [espada][()][pocao][()][()]
livres.insert(1); livres.insert(3); livres.insert(4);
*livres.begin();        // 1  -> o primeiro buraco
livres.size();          // 3  -> entradas livres
```

**Alternativa ao `set`:** guardar as entradas numa `list<Entrada>` (ela tem
`sort` próprio). Não recomendo: para descartar a "entrada 3" seria preciso
andar com um iterador até ela, e o acesso por posição é o que o menu mais faz.

Não uso `find` porque a busca de "uma entrada do mesmo item com espaço" tem
duas condições, e isso exigiria uma função de comparação ou uma lambda. Um
`for` simples resolve.

---

## 3. Métodos previstos

Sem `cin`/`cout` nas classes: elas devolvem `bool`, `int` ou valores, e a
interface decide a mensagem.

**Item** — `Item(string nome, int pesoGramas)`, `getNome()`,
`getPesoGramas()`, `maxPorEntrada()` (1 se `peso >= 2000`, senão 3).

**Catalogo** — construtor que preenche o `map` com a lista fixa;
`bool buscar(const string& nome, Item& resultado) const` (devolve `false` se
não existir); `const map<string, Item>& getItens() const`, para a interface
listar.

**Entrada** — `Entrada()` (vazia), `Entrada(const Item&, int qtd)`,
`estaVazia()`, `getItem()`, `getQuantidade()`, `pesoTotalGramas()`,
`temEspaco()` (quantidade < `maxPorEntrada`), `adicionarUm()`,
`bool remover(int qtd)`, `bool operator<(const Entrada& outra) const`.

**Inventario** — constantes `MAX_ENTRADAS = 5`, `MAX_PESO_GRAMAS = 10000`;
`int coletar(const Item&, int qtd)` (devolve quantas unidades **couberam** e
coleta só essas); `bool descartar(int posicao, int qtd)`; `pesoTotalGramas()`,
`entradasOcupadas()`, `set<int> posicoesLivres() const`,
`const Entrada& getEntrada(int posicao) const`; `ordenar()` (privado, chamado
no fim de `coletar`).

**Personagem** — `Personagem(string nome)`, `getNome()`, `Inventario&
getInventario()`.

**Interface** — `int lerInteiro(string pergunta)` (pede de novo se vier
texto), `void mostrarInventario(const Personagem&)`, `void
mostrarCatalogo(const Catalogo&)`, `void menuColetar(...)`, `void
menuDescartar(...)`, `void executarMenu(...)`.

### Como a coleta funciona (uma unidade por vez)

```text
para cada unidade pedida:
    se peso atual + peso do item > 10 kg  -> para
    se existe entrada do mesmo item com espaço -> soma 1 nela
    senão, se existe posição livre             -> cria entrada com 1 no primeiro buraco
    senão                                      -> para
ordena por peso
devolve quantas entraram
```

Isso já cobre os seus exemplos: 2 poções + 2 vira 3 numa entrada e 1 em outra,
e com 4/5 entradas e 9,8 kg a poção de 0,5 kg é recusada. Quando
`coletar` devolve menos do que foi pedido, a interface explica o motivo
consultando o peso e as entradas livres.

---

## 4. Arquivos

```text
include/  Item.hpp  Catalogo.hpp  Entrada.hpp  Inventario.hpp  Personagem.hpp  Interface.hpp
src/      Item.cpp  Catalogo.cpp  Entrada.cpp  Inventario.cpp  Personagem.cpp  Interface.cpp  main.cpp
testes/   um teste_*.cpp por etapa (fora de src/, para não entrar no executável)
exemplos/ cenários de entrada para o menu (a partir da etapa 8)
```

O comando do `README.md` continua valendo o tempo todo:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema
```

Os testes das etapas 1 a 7 usam `assert` (de `<cassert>`): se uma condição
for falsa, o programa para e mostra a linha. Cada um compila com um comando
próprio, escrito na etapa, que fica anotado no `README.md`.

---

## 5. Etapas

Cada etapa termina compilando sem avisos e com algo para rodar. Faça um
commit no fim de cada uma.

### Etapa 1 — `Item` e esqueleto do projeto
- Cria `Item.hpp/.cpp` e um `main.cpp` provisório que só escreve "Mochila-rpg
  em construcao", para o comando do README funcionar desde já.
- Teste `testes/teste_item.cpp`: espada (2000 g) tem `maxPorEntrada() == 1`,
  pocao (500 g) tem 3, e um item de exatamente 2000 g tem 1.
- Compilar: `g++ -std=c++11 -Wall -Wextra testes/teste_item.cpp src/Item.cpp -Iinclude -o teste_item`

### Etapa 2 — `Catalogo` com `map`
- Cria `Catalogo.hpp/.cpp` com os itens fixos.
- Teste: `buscar("pocao")` devolve `true` e 500 g; `buscar("dragao")` e
  `buscar("Pocao")` devolvem `false`; percorrer `getItens()` dá os nomes em
  ordem alfabética.

### Etapa 3 — `Entrada` e `operator<`
- Cria `Entrada.hpp/.cpp`.
- Teste: entrada vazia; somar até 3 poções e `temEspaco()` virar `false`;
  espada com 1 já sem espaço; `remover` mais do que tem devolve `false`; um
  `vector<Entrada>` desordenado, com uma vazia no meio, fica
  `[pao][pocao][espada][()]` depois do `sort`.

### Etapa 4 — `Inventario`: coletar uma unidade
- Cria `Inventario.hpp/.cpp` com o `vector` de 5 entradas, `posicoesLivres()`
  com `set`, consultas de peso e entradas, e `coletar(item, 1)`.
- Teste: 4 poções viram uma entrada com 3 e outra com 1; duas espadas ficam em
  duas entradas; com o peso no limite a coleta devolve 0; com 5 entradas
  cheias a coleta de item novo devolve 0.

### Etapa 5 — Coleta de várias unidades, coleta parcial e ordenação
- `coletar(item, qtd)` com qualquer quantidade e `ordenar()` no fim.
- Teste: 2 poções + 2 poções = entradas de 3 e 1; o cenário "4/5 entradas e
  9,8 kg, pegar 1 poção" devolve 0; pedir 10 poções num inventário vazio
  devolve 10 (2 entradas de 3, 1 de 3 e 1 de 1 = 5 kg); a ordem final fica
  do mais leve para o mais pesado.

### Etapa 6 — Descarte
- `descartar(posicao, qtd)`.
- Teste: tirar 1 de 3 poções deixa 2; tirar tudo deixa `[()]` **na mesma
  posição**; posição fora de 1–5, posição vazia, quantidade 0 ou maior que a
  da entrada devolvem `false` e não mudam nada; depois do buraco, uma nova
  coleta ocupa o buraco e reordena.

### Etapa 7 — `Personagem`
- Cria `Personagem.hpp/.cpp`.
- Teste: o nome volta igual e o inventário começa vazio (0/5, 0 kg).

### Etapa 8 — Interface: nome e tabela
- Cria `Interface.hpp/.cpp` com `lerInteiro` e `mostrarInventario`. O
  `main.cpp` pede o nome (se vier vazio, pede de novo) e mostra a tabela vazia.
- Teste: `./sistema < exemplos/cenario_nome.txt` mostra a tabela no formato
  combinado no ponto 7 da seção 0.

### Etapa 9 — Menu completo e mensagens de erro
- Menu `1-Coletar, 2-Descartar, 3-Ver inventario, 0-Sair`. A tabela aparece
  depois de cada ação.
- Mensagens: opção inválida, texto no lugar de número, item fora do catálogo,
  quantidade 0 ou negativa, coleta recusada ou parcial (dizendo se foi por
  peso ou por entradas), entrada vazia ou inexistente no descarte, descartar
  com o inventário vazio.
- Exemplos em `exemplos/`:
  - `cenario_coleta.txt`: acúmulo de poções e coleta parcial;
  - `cenario_limites.txt`: bater nos 10 kg e nas 5 entradas;
  - `cenario_descarte.txt`: descarte parcial, buraco e recoleta;
  - `cenario_erros.txt`: letras no lugar de números e nomes errados.
- Rodar todos os cenários e conferir a saída com o que você espera.

### Etapa 10 — Fechamento
- Rodar de novo todos os testes e cenários.
- Conferir o `README.md`: comando de compilação, comandos dos testes e lista de
  arquivos. As seções "Onde uso a STL" e "Como usei a IA" são suas.
