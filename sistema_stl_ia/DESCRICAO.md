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
[poção(0.5)3]  3.5/10 kg
[()]
[()]
[()]
