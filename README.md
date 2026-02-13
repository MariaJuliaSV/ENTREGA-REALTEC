\# Desafio - Processamento de CSV (C)



Programa em C que lê um arquivo `dados.csv` (separado por `;`) e gera:



\- saldo final por conta (ordem alfabética)

\- total de créditos e débitos

\- quantidade de lançamentos processados

\- transações bloqueadas por saldo insuficiente (rollback)



\## Entrada



O arquivo `dados.csv` deve estar na raiz do projeto no formato:



data;conta;tipo;valor;descricao



\## Testes



O arquivo `dados.csv` contém o exemplo base do enunciado

e lançamentos adicionais para validar múltiplas contas,

débitos, créditos e cenários de rollback.



\## Etapas Implementadas



O programa implementa as etapas 1, 2 e 4 do desafio:



\- leitura e processamento do arquivo CSV

\- cálculo de saldos e geração do resumo financeiro

\- registro de rollbacks para débitos com saldo insuficiente



Débitos que causariam saldo negativo não são aplicados.

Esses casos são registrados e exibidos no relatório final,

preservando a integridade dos saldos.



\## Como compilar



gcc -o app src/main.c



\## Como executar



./app



(No Windows: app.exe)



