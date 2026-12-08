# Plano de implementação — Mochila-rpg

Baseado em `DESCRICAO.md` (com as perguntas respondidas) e nas regras do
`AGENTS.md`: C++11, só biblioteca padrão, sem `new`/`delete`, sem lambda e sem
`unordered_map`, uma classe por par `include/Nome.hpp` + `src/Nome.cpp`, e
nenhum `cin`/`cout` dentro das classes.

## 1. Regras do sistema (resumo do que a descrição decidiu)

- Um único personagem, cujo nome é pedido no início do programa.
- O inventário tem **5 entradas** e no máximo **10 kg** no total.
- A coleta é recusada quando **qualquer um** dos dois limites seria passado.
- O peso de uma entrada é **peso da unidade × quantidade** (3 poções de
  0,5 kg = 1,5 kg).
- Cada entrada guarda no máximo **3 unidades**. Itens com peso **≥ 2 kg**
  guardam no máximo **1** por entrada.
- O mesmo item pode ocupar mais de uma entrada. Ao coletar, primeiro se
  completam as entradas desse item que ainda têm espaço, depois se abrem
  entradas novas. Exemplo: com 2 poções, coletar 2 deixa uma entrada com 3 e
  outra com 1.
- Dá para coletar várias unidades de uma vez. Se só couber uma parte, essa
  parte é coletada e o usuário é avisado de quantas ficaram de fora e por quê.
- Os itens vêm de uma **lista fixa** (catálogo), cada um com o seu peso.
- O descarte é **pela posição da entrada** (1 a 5), e dá para descartar só
  parte da quantidade. Uma entrada que fica vazia vira um buraco `[()]` e as
  outras não mudam de lugar.
- Não existe a função "usar".
- Menu: `1-Coletar`, `2-Descartar`, `3-Ver inventário`, `0-Sair`. A tabela
  aparece depois de cada ação.
- Os itens aparecem na ordem em que foram coletados.

## 2. Decisões que eu tomei (confirme ou mude)

São as "perguntas de detalhe" que ficaram sem resposta. Escolhi o jeito mais
simples. Se concordar, vale copiar estas decisões para o `DESCRICAO.md`.

1. **Onde entra um item novo quando há buracos?** No **primeiro buraco** (a
   posição livre de menor número). Isso conflita um pouco com "ordem de
   coleta": se a entrada 2 foi esvaziada, o próximo item novo aparece na
   posição 2, antes de itens mais antigos. A alternativa seria nunca reaproveitar
   buracos, mas aí o inventário "trava" com entradas vazias. **Esta é a única
   decisão que muda o funcionamento. Confirme antes da etapa 4.**
2. **Peso guardado em gramas (`int`), mostrado em kg.** Com `double`, somas
   como `0.1 + 0.2` não dão exatamente `0.3`, e a comparação com o limite de
   10 kg pode falhar por um erro minúsculo. Com gramas, `10000` é exato.
   Exemplo: `int peso = 500;` e na tela aparece `0.5 kg`.
3. **Catálogo inicial** (você pode trocar): espada 2 kg, escudo 3 kg,
   pocao 0,5 kg, pao 0,3 kg, corda 1 kg, flecha 0,1 kg. Sugiro nomes **sem
   acento**, porque `ç` e `ã` digitados no terminal podem vir com codificação
   diferente e a busca falhar.
4. **Nome do item digitado exatamente como aparece no catálogo** (letras
   minúsculas). "Pocao" com P maiúsculo não é encontrado e gera mensagem de
   erro.
5. **"Voltar de onde parou":**
   - texto onde se esperava número, ou número fora do intervalo → mensagem e
     **pede o mesmo dado de novo**;
   - regra recusada (inventário cheio, peso excedido, item que não existe no
     catálogo, entrada vazia, quantidade maior do que a da entrada) →
     mensagem e **volta ao menu**.
6. **Limites fixos** (5, 10 kg, 3, 2 kg) como constantes dentro de
   `Inventario` e `Item`. Não são configuráveis.
7. **Formato da tabela:**
   ```text
   NOME: Thorfin

   INVENTÁRIO:
   1 [espada (2.0 kg) x1]
   2 [pocao (0.5 kg) x3]
   3 [()]
   4 [()]
   5 [()]
   Entradas: 2/5   Peso: 3.5/10.0 kg
   ```
   Mostra o peso **da unidade**, com 1 casa decimal (2 casas se o catálogo
   tiver algo como 0,25 kg). O número da posição aparece porque o descarte é
   por posição.

## 3. Classes

### `Item` — `include/Item.hpp`, `src/Item.cpp`

Um tipo de item e a quantidade dele numa entrada, como você imaginou na
descrição.

| Guarda | Tipo |
| --- | --- |
| nome | `std::string` |
| peso de uma unidade, em gramas | `int` |
| quantidade na entrada | `int` (0 = entrada vazia) |

Métodos principais:

- `getNome()`, `getPeso()`, `getQuantidade()`, `setQuantidade(int)`
- `pesoTotal()` → `peso * quantidade`
- `maxPorEntrada()` → `1` se `peso >= 2000`, senão `3`
- `estaVazio()` → `quantidade == 0`
- `bool operator==(const Item& outro) const` → compara **só o nome**. É ele
  que o `std::find` usa para achar entradas do mesmo item (requisito da STL).

No catálogo, o `Item` é guardado com quantidade 1, como um "modelo".

### `Catalogo` — `include/Catalogo.hpp`, `src/Catalogo.cpp`

A lista fixa de itens conhecidos.

| Guarda | Container | Por quê |
| --- | --- | --- |
| itens conhecidos | `std::map<std::string, Item>` (nome → item) | A busca é pelo nome que o usuário digita, e o `map` encontra pela chave sem percorrer tudo. Ele também mantém os nomes em ordem alfabética, o que deixa a lista mostrada na coleta organizada sem precisar de `sort`. |

Métodos:

- construtor que preenche o catálogo;
- `bool buscar(const std::string& nome, Item& resultado) const` → devolve
  `false` se o nome não existe;
- `std::vector<Item> listar() const` → todos os itens, para a interface
  mostrar.

### `Inventario` — `include/Inventario.hpp`, `src/Inventario.cpp`

As 5 entradas e as regras de coleta e descarte.

| Guarda | Container | Por quê |
| --- | --- | --- |
| as entradas | `std::vector<Item>` com tamanho fixo 5 | As posições são fixas e o usuário escolhe pelo número. Acesso por índice (`entradas[i]`) é o mais direto. Buraco = `Item` com quantidade 0. |
| posições livres | `std::set<int>` | Guarda os índices dos buracos. O `set` já mantém tudo ordenado, então `*livres.begin()` é sempre o primeiro buraco, que é onde entra um item novo (decisão 1). Ele também não deixa a mesma posição aparecer duas vezes. |
| constantes | `MAX_ENTRADAS = 5`, `MAX_PESO = 10000` (gramas) | |

Cuidado: o `vector` e o `set` precisam concordar. Toda vez que uma entrada
fica vazia, a posição entra no `set`. Toda vez que um buraco é ocupado, ela
sai. Só dois métodos privados mexem nisso, para não esquecer em algum lugar.

Métodos:

- `int coletar(const Item& modelo, int quantidade)` → devolve **quantas
  unidades entraram** (de 0 até `quantidade`):
  1. usa `std::find` com `Item::operator==` para achar entradas do mesmo item
     que ainda têm espaço e completa essas entradas;
  2. depois ocupa buracos (o primeiro do `set`), respeitando `maxPorEntrada()`;
  3. antes de cada unidade, confere se o peso total continua ≤ 10 kg; se
     não, para ali.
- `std::string motivoRecusa(const Item& modelo) const` → `"peso maximo
  atingido"` ou `"sem entradas livres"`. É uma `string`, não um `cout`: quem
  mostra é a interface.
- `bool descartar(int posicao, int quantidade)` → `false` se a posição é
  inválida, se a entrada está vazia ou se a quantidade é ≤ 0 ou maior do que
  a da entrada. Se a entrada zerar, ela vira buraco e a posição volta para o
  `set`.
- `const Item& getEntrada(int posicao) const`, `int entradasUsadas() const`,
  `int pesoAtual() const`, `bool estaVazio() const`.

### `Personagem` — `include/Personagem.hpp`, `src/Personagem.cpp`

| Guarda | Tipo |
| --- | --- |
| nome | `std::string` |
| inventário | `Inventario` (guardado direto, sem ponteiro) |

Métodos: `getNome()`, `Inventario& getInventario()` e a versão `const`.

### Interface — `include/Interface.hpp`, `src/Interface.cpp`, `src/main.cpp`

Não é classe: são funções, e só elas usam `cin` e `cout`.

- `int lerInteiro(const std::string& pergunta, int min, int max)` → repete a
  pergunta até o usuário digitar um número válido. Usa `cin.clear()` e
  `cin.ignore(...)` para não entrar em laço infinito quando ele digita texto.
- `std::string lerTexto(const std::string& pergunta)` → não aceita texto vazio.
- `void mostrarInventario(const Personagem& p)` → imprime a tabela do item 2.7.
- `void mostrarCatalogo(const Catalogo& c)`
- `void menuColetar(...)`, `void menuDescartar(...)`
- `main.cpp`: pede o nome, cria o `Personagem` e o `Catalogo` e roda o laço do
  menu.

### Onde está cada requisito da STL

| Requisito | Onde |
| --- | --- |
| `map` | `Catalogo`: `map<string, Item>` |
| `set` ou `list` | `Inventario`: `set<int>` de posições livres |
| `find` com `operator==` de uma classe sua | `Inventario::coletar` usa `std::find` em `vector<Item>`, com `Item::operator==` |

## 4. Etapas

Ao fim de cada etapa: compile com
`g++ -std=c++11 -Wall -Wextra src/*.cpp -Iinclude -o sistema`, rode, confira
e faça um commit. Nas etapas 1 a 5, o `main.cpp` é **temporário**. Ele só
cria objetos e imprime resultados para você conferir, e é substituído pelo
menu na etapa 6.

### Etapa 1 — `Item`

- Criar `Item.hpp`/`Item.cpp` com atributos, getters, `pesoTotal`,
  `maxPorEntrada`, `estaVazio` e `operator==`.
- `main.cpp` temporário: cria uma espada (2000 g) e uma poção (500 g, qtd 3).
- **Teste:** deve imprimir `maxPorEntrada` igual a 1 para a espada e 3 para a
  poção, `pesoTotal` da poção igual a 1500, e `pocao == pocao` verdadeiro e
  `pocao == espada` falso.

### Etapa 2 — `Catalogo`

- Criar `Catalogo.hpp`/`Catalogo.cpp` com o `map` e os itens da decisão 3.
- **Teste:** `buscar("pocao", ...)` devolve `true` e peso 500;
  `buscar("dragao", ...)` devolve `false`; `listar()` vem em ordem alfabética.

### Etapa 3 — `Inventario` vazio e a tabela na tela

- Criar `Inventario` com o `vector` de 5 entradas, o `set` de posições livres
  e as consultas (`getEntrada`, `entradasUsadas`, `pesoAtual`).
- Criar `Interface.hpp`/`Interface.cpp` só com `mostrarInventario` (por
  enquanto recebendo nome e inventário).
- **Teste:** mostra 5 linhas `[()]`, `Entradas: 0/5` e `Peso: 0.0/10.0 kg`.

### Etapa 4 — Coletar

- `coletar` e `motivoRecusa`, com as regras de acúmulo, peso e coleta parcial.
- **Teste** (cada caso impresso no `main` temporário):
  - 3 poções → 1 entrada com 3;
  - mais 2 poções → nova entrada com 2; mais 2 → completa 3 e abre outra com 1;
  - 2 espadas → 2 entradas com 1 cada;
  - com 4 entradas usadas e 9,8 kg, coletar 1 poção → devolve 0 e o motivo é
    peso;
  - 5 entradas cheias → devolve 0 e o motivo é "sem entradas livres";
  - pedir 5 poções quando só cabem 2 → devolve 2.

### Etapa 5 — Descartar

- `descartar(posicao, quantidade)`, devolvendo a posição ao `set` quando a
  entrada zera.
- **Teste:** descartar 1 de 3 poções deixa 2; descartar tudo deixa `[()]`
  naquela posição sem mover as outras; a próxima coleta de um item novo ocupa
  esse buraco; descartar uma posição vazia, a posição 9 ou mais do que existe
  devolve `false`.

### Etapa 6 — `Personagem` e o menu

- Criar `Personagem`.
- Completar a interface com `lerInteiro`, `lerTexto`, `mostrarCatalogo`,
  `menuColetar`, `menuDescartar`, e trocar o `main.cpp` temporário pelo menu
  definitivo.
- Criar `exemplos/cenario1.txt`, o caminho feliz: nome Thorfin, coletar
  espada x1, coletar pocao x3, ver inventário, sair. Ele deve mostrar a tabela
  do exemplo da descrição.
- **Teste:** `./sistema < exemplos/cenario1.txt`.

### Etapa 7 — Casos de erro e README

- Criar `exemplos/cenario2_erros.txt`: texto no lugar de número, opção 7 no
  menu, item que não existe no catálogo, quantidade 0, descartar entrada
  vazia, descartar mais do que existe.
- Criar `exemplos/cenario3_limites.txt`: encher as 5 entradas, estourar os
  10 kg, coleta parcial.
- Corrigir o que aparecer. Atualizar a seção "Arquivos" do `README.md`, se
  algo mudou. O comando de compilação continua o mesmo, porque usa
  `src/*.cpp`.
- **Teste:** rodar os três cenários e conferir que nenhum trava ou entra em
  laço infinito.

## 5. Arquivos ao final

```text
include/Item.hpp        src/Item.cpp
include/Catalogo.hpp    src/Catalogo.cpp
include/Inventario.hpp  src/Inventario.cpp
include/Personagem.hpp  src/Personagem.cpp
include/Interface.hpp   src/Interface.cpp
                        src/main.cpp
exemplos/cenario1.txt
exemplos/cenario2_erros.txt
exemplos/cenario3_limites.txt
```
