# Descrição do sistema

Escreva este arquivo sem IA, antes de qualquer código. Apague as instruções
em itálico quando preencher.

## Nome e ideia

Mochila-rpg

## O que o sistema guarda

Itens (que contém nome, peso e quantidade), personagem (que possui nome) e inventário (que possui limite de espaço)

## O que dá para fazer

O menu do espaço do inventário deve ser composto por uma tabela com 5 entradas, as quais devem totalizar no máximo 10 kg. Os comandos possíveis serão a coleta e descarta itens, com limite de peso e itens que
se acumulam (três poções ocupam uma entrada com quantidade 3, essa sendo a quantidade máxima por entrada)

## Regras

Não deve ser permitido a coleta de novos itens quando o espaço do inventário estiver no máximo. Itens com mais de 2kg só podem ter uma quantidade de 1 em sua entrada. 

## Quando algo dá errado

mostre uma mensagem de erro com uma breve indicação do motivo e depois volte da onde parou antes do erro.

## Classes que eu imagino

classe de pessoa vai indicar o nome personagem do indivíduo

classe de itens vai indicar o nome, peso e quantidade do item na entrada selecionada

classe de inventário vai indicar o número de entradas e peso disponíveis em contraste com a quantidade total

## Exemplo de uso

interface
NOME: Thorfin

INVENTÁRIO: 
[espada(2kg)1]  2/5 entradas
[pocao(0.5)3]  3.5/10 kg
[()]
[()]
[()]



## PERGUNTAS RESPONDIDAS

1. Qual é o "limite de espaço"?
A descrição fala em 5 entradas, 10 kg e "espaço no máximo", mas não diz qual desses limites a regra usa.

A coleta é bloqueada quando qualquer um dos dois limites (entradas ou peso) for atingido? 
R: Isso mesmo, quando qualquer um dos dois valores bater.
Exemplo: o inventário tem 4/5 entradas e 9,8 kg e você tenta pegar uma poção de 0,5 kg. A coleta é recusada?
R: Exatamente.

2. O peso é por unidade ou da entrada inteira?
R: Da entrada inteira.
No exemplo, poção(0.5)3 parece dizer que cada poção pesa 0,5 kg e a entrada soma 1,5 kg. Isso está certo?
R: Isso está certo sim.

4. "Mais de 2 kg" quer dizer > 2 ou ≥ 2?
R: Quer dizer => 2 kg.
A espada pesa exatamente 2 kg. Pela regra escrita, ela poderia acumular até 3 numa entrada. Era isso que você queria?
R: Não, a justificativa está na resposta anterior.


5. O que acontece quando uma entrada passa de 3?
Se já tenho 3 poções e pego mais uma, ela abre uma nova entrada?
Pode haver duas entradas do mesmo item?
R: Isso, ela abriria uma nova entrada, podendo haver duas entradas do mesmo item.
Se tenho 2 poções e pego 2, fica 3 numa entrada e 1 em outra?
R: Isso mesmo.
Dá para coletar várias unidades de uma vez? Se só couber parte (por peso ou por entradas), coleta parte ou recusa tudo?
R: Daria para coletar várias unidades de uma vez sim, e se só couber parte, essa parte será coletada

6. De onde vêm os itens?

Existe uma lista fixa de itens conhecidos (espada 2 kg, poção 0,5 kg…)?
Ou o usuário digita nome e peso a cada coleta? Se for assim e ele digitar "poção" com outro peso, o que acontece?
R: Deverá ter uma lista fixa de itens conhecidos com suas respectivas características. Nomes sem acento no catálogo: "pocao" em vez de "poção", porque acentos digitados no terminal podem atrapalhar a busca.

7. Como funciona o descarte?

Você escolhe o item pelo nome ou pelo número da entrada?
R: Pela entrada.
Dá para descartar só parte da quantidade (1 de 3 poções)?
R: Sim, deverá ser possível.
Se o item está em duas entradas, de qual delas sai?
R: Da entrada selecionada pelo usuário.
Quando uma entrada fica vazia, as de baixo sobem ou fica um buraco [()] naquela posição?
R: Fica um buraco.

7. "Usar" item faz parte do sistema?
R: Não
A ideia do enunciado inclui usar itens, mas a sua descrição só fala em coletar e descartar. Usar uma poção gasta 1 unidade e tem algum efeito?
R: Não haverá essa função.

8. Personagem

É um único personagem, cujo nome é pedido quando o programa começa?
R: Isso mesmo.
Ou dá para ter vários, cada um com o seu inventário? Isso muda bastante as classes.
R: Só haverá um usário.

9. Quais são as opções do menu?
A descrição mostra a tabela do inventário, mas não lista as opções. Seriam, por exemplo, 1-Coletar, 2-Descartar, 3-Ver inventário, 0-Sair? A tabela aparece depois de cada ação?
R: As opções devem ser feitas desta maneira: 1-Coletar, 2-Descartar, 3-Ver inventário, 0-Sair. A tabela aparece sim depois de cada ação.

11. Os itens aparecem em que ordem?
Por ordem de coleta, por nome ou por peso? Isso importa porque o enunciado exige sort ou find com operator</operator== numa classe sua.
R: Os itens aparecerão por ordem de peso, do menor para o maior.

Perguntas de detalhe

Se quiser, pode dizer "escolha o jeito mais simples" para estas:

Mensagens de erro: "volte de onde parou" significa voltar ao menu ou pedir de novo o mesmo dado? Quais casos devem ter mensagem? Por exemplo: inventário cheio, peso excedido, item não encontrado no descarte, inventário vazio, texto digitado onde se esperava número, peso zero ou negativo, nome vazio.
Nomes: "Poção" e "poção" contam como o mesmo item? E "pocao", sem acento?
Limites: 5 entradas, 10 kg e 3 por entrada são fixos, ou o inventário recebe esses valores ao ser criado?
Formato da tabela: no exemplo, a espada aparece como 2kg e a poção como 0.5, sem "kg". Qual formato vale? Quantas casas decimais mostrar?
Classe Item: a quantidade fica no próprio Item ou numa entrada separada (item + quantidade)? A sua descrição coloca a quantidade dentro de "itens", mas quantidade é algo da entrada, não do tipo de item.
