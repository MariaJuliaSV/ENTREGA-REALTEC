#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTAS 100
#define MAX_ROLLBACKS 100

// ================= ESTRUTURAS ================= //

typedef struct {
    char nome[50];
    float saldo;
} Conta;

typedef struct {
    char conta[50];
    char data[20];
    float valor;
    float saldoMantido;
    char descricao[100];
} Rollback;

// ================= VARIÁVEIS GLOBAIS ================= //

Conta contas[MAX_CONTAS];
int totalContas = 0;

Rollback rollbacks[MAX_ROLLBACKS];
int totalRollbacks = 0;

// ================= FUNÇÕES ================= //

void removerQuebraLinha(char *s) {
    if (!s) return;
    int n = (int)strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

int buscarOuCriarConta(char *nome) {
    for (int i = 0; i < totalContas; i++) {
        if (strcmp(contas[i].nome, nome) == 0) {
            return i;
        }
    }

    if (totalContas >= MAX_CONTAS) {
        return -1;
    }

    strcpy(contas[totalContas].nome, nome);
    contas[totalContas].saldo = 0;
    totalContas++;

    return totalContas - 1;
}

void ordenarContas() {
    for (int i = 0; i < totalContas - 1; i++) {
        for (int j = i + 1; j < totalContas; j++) {
            if (strcmp(contas[i].nome, contas[j].nome) > 0) {
                Conta temp = contas[i];
                contas[i] = contas[j];
                contas[j] = temp;
            }
        }
    }
}

// ================= FUNÇÃO PRINCIPAL ================= //

int main(void) {

    FILE *arquivo = fopen("dados.csv", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    char linha[256];

    float totalCreditos = 0;
    float totalDebitos = 0;
    int quantidadeLancamentosProcessados = 0;

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        char *data = strtok(linha, ";");
        char *conta = strtok(NULL, ";");
        char *tipoStr = strtok(NULL, ";");
        char *valorStr = strtok(NULL, ";");
        char *descricao = strtok(NULL, "\n");

        if (!data || !conta || !tipoStr || !valorStr) {
            continue;
        }
        if (descricao == NULL) descricao = "";

        removerQuebraLinha(descricao);

        float valor = atof(valorStr);
        char tipo = tipoStr[0];

        int indice = buscarOuCriarConta(conta);
        if (indice < 0) {
            printf("Limite de contas atingido.\n");
            break;
        }

        quantidadeLancamentosProcessados++;

        if (tipo == 'C') {

            contas[indice].saldo += valor;
            totalCreditos += valor;

        } else if (tipo == 'D') {

            // ===== ROLLBACK LÓGICO ===== //
            if (contas[indice].saldo - valor < 0) {

                if (totalRollbacks < MAX_ROLLBACKS) {
                    strcpy(rollbacks[totalRollbacks].conta, conta);
                    strcpy(rollbacks[totalRollbacks].data, data);
                    rollbacks[totalRollbacks].valor = valor;
                    rollbacks[totalRollbacks].saldoMantido = contas[indice].saldo;
                    strcpy(rollbacks[totalRollbacks].descricao, descricao);
                    totalRollbacks++;
                }

            } else {

                contas[indice].saldo -= valor;
                totalDebitos += valor;
            }
        }
    }

    fclose(arquivo);

    ordenarContas();

    // ================= RELATÓRIO FINAL ================= //

    printf("\n===== SALDO FINAL POR CONTA =====\n");
    for (int i = 0; i < totalContas; i++) {
        printf("%s: %.2f\n", contas[i].nome, contas[i].saldo);
    }

    printf("\n===== RESUMO GERAL =====\n");
    printf("Total de creditos: %.2f\n", totalCreditos);
    printf("Total de debitos: %.2f\n", totalDebitos);
    printf("Quantidade de lancamentos processados: %d\n", quantidadeLancamentosProcessados);

    if (totalRollbacks > 0) {
        printf("\n===== LANCAMENTOS BLOQUEADOS POR SALDO INSUFICIENTE (ROLLBACK) =====\n");
        for (int i = 0; i < totalRollbacks; i++) {
            printf("Conta: %s | Data: %s | Valor: %.2f | Saldo mantido: %.2f | Desc: %s\n",
                   rollbacks[i].conta,
                   rollbacks[i].data,
                   rollbacks[i].valor,
                   rollbacks[i].saldoMantido,
                   rollbacks[i].descricao);
        }
    } else {
        printf("\nNenhum rollback detectado.\n");
    }

    return 0;
}
