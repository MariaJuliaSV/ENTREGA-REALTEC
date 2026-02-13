# Desafio - Processamento de CSV (C)

Programa em C compatível com compiladores GCC padrão que lê um arquivo dados.csv (separado por ;) e gera:

- saldo final por conta (ordem alfabética)
- total de créditos e débitos
- quantidade de lançamentos processados
- transações bloqueadas por saldo insuficiente (rollback)

## Entrada

O arquivo dados.csv deve estar na raiz do projeto no formato:

data;conta;tipo;valor;descricao

## Testes

O arquivo dados.csv contém o exemplo base do enunciado
e lançamentos adicionais ficticios para validar múltiplas contas,
débitos, créditos e cenários de rollback.

## Etapas Implementadas

O programa implementa as etapas 1, 2 e 4 do desafio:

- leitura e processamento do arquivo CSV
- cálculo de saldos e geração do resumo financeiro
- registro de rollbacks para débitos com saldo insuficiente

Débitos que causariam saldo negativo não são aplicados.
Esses casos são registrados e exibidos no relatório final,
preservando a integridade dos saldos.
As intercorrências previstas na etapa 2 são tratadas como rollbacks lógicos,
sendo exibidas no relatório final como transações bloqueadas por saldo insuficiente.

## Como compilar

gcc -o app src/main.c

## Como executar

Linux/macOS:
./app

Windows:
app.exe



