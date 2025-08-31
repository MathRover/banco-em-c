#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

int main() {
    int n1;
    int notas[7] = {100, 50, 20, 10, 5, 2, 1}; 
    float valor;
    float saldo = 2300.00;
    float chekespecial = 500.00;
    SetConsoleOutputCP(CP_UTF8);

    do {
        printf("\nSeu saldo é de R$ %.2f (Cheque especial disponível: R$ %.2f)\n", saldo, chekespecial);
        printf("[1] Iniciar transação\n");
        printf("[2] Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &n1);

        if (n1 == 1) {
            printf("Digite o valor a ser sacado: ");
            scanf("%f", &valor);

            if ((int)valor != valor || valor <= 0) {
                printf("Digite um valor inteiro positivo!\n");
            } else if (valor > (saldo + chekespecial)) {
                printf("Limite insuficiente! Você só pode sacar até R$ %.2f\n", saldo + chekespecial);
            } else if (valor > saldo) {
                int escolha;
                printf("Saldo insuficiente, deseja usar o cheque especial? (1 - Sim | 2 - Não): ");
                scanf("%d", &escolha);

                if (escolha == 1) {
                    float diferenca = valor - saldo;
                    saldo = 0;
                    chekespecial -= diferenca;

                    printf("Você sacou R$ %.2f utilizando o cheque especial.\n", valor);
                    printf("Notas entregues:\n");

                    int saque = (int)valor;
                    for (int i = 0; i < 7; i++) {
                        int qtd = saque / notas[i];
                        if (qtd > 0) {
                            printf("%d notas de R$ %d\n", qtd, notas[i]);
                            saque -= qtd * notas[i];
                        }
                    }

                    printf("Saldo atual: R$ %.2f | Cheque especial restante: R$ %.2f\n", saldo, chekespecial);
                } else {
                    printf("Transação cancelada. Encerrando programa...\n");
                    break;
                }
            } else {
                saldo -= valor;
                printf("Você sacou R$ %.2f\n", valor);
                printf("Notas entregues:\n");

                int saque = (int)valor;
                for (int i = 0; i < 7; i++) {
                    int qtd = saque / notas[i];
                    if (qtd > 0) {
                        printf("%d notas de R$ %d\n", qtd, notas[i]);
                        saque -= qtd * notas[i];
                    }
                }

                printf("Saldo atual: R$ %.2f | Cheque especial restante: R$ %.2f\n", saldo, chekespecial);
            }

        } else if (n1 == 2) {
            printf("Saindo...\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }

    } while (n1 != 2);

    return 0;
}
