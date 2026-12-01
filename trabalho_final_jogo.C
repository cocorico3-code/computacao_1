#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void desenharTabuleiro(int pos[3]) {
    printf("\n+-------+-------+-------+-------+-------+\n");
    for (int i = 0; i < 25; i++) {
        int casa = i + 1;
        int tam_texto = 0;

        printf("| ");

        if (pos[0] == casa) { printf("J1"); tam_texto += 2; }
        if (pos[1] == casa) { printf("J2"); tam_texto += 2; }
        if (pos[2] == casa) { printf("C"); tam_texto += 1; }

        if (tam_texto == 0) {
            printf("%2d   ", casa);
        } else {
            for (int e = 0; e < 5 - tam_texto; e++) printf(" ");
        }

        if ((i + 1) % 5 == 0) {
            printf("|\n+-------+-------+-------+-------+-------+\n");
        }
    }
}

int main() {
    int pos[3] = {1, 1, 1}; 
    int ultimo_dado[3] = {0, 0, 0};
    int amaldicoado[3] = {0, 0, 0};
    
    char *nomes[3] = {"Jogador 1", "Jogador 2", "Computador"};
    int vencedor = -1;

    srand(time(NULL));

    printf("=== CORRIDA COSMICA 5x5 ===\n");
    printf("R1: Movimento final 3 volta uma fileira (ou volta pro inicio).\n");
    printf("R2: Parar na casa 24 zera seu progresso.\n");
    printf("R3: Tirar o mesmo dado 2x seguidas dobra o valor.\n");
    printf("R4: Cair na mesma casa gera Disputa. Perdedor perde 3 no prox. movimento.\n");

    while (vencedor == -1) {
        desenharTabuleiro(pos);

        for (int i = 0; i < 3; i++) {
            if (i < 2) {
                printf("\n%s, pressione ENTER para rolar...", nomes[i]);
                getchar();
            } else {
                printf("\nTurno do %s...\n", nomes[i]);
            }

            int dado = rand() % 6 + 1;
            int movimento = dado;
            printf("%s tirou %d no dado.\n", nomes[i], dado);

            // REGRA 3: Dados iguais seguidos
            if (dado == ultimo_dado[i]) {
                movimento = dado * 2;
                printf("=> REGRA 3! Dado repetido. Movimento dobrou para %d!\n", movimento);
            }
            ultimo_dado[i] = dado;

            // Aplicação da maldição (Regra 4)
            if (amaldicoado[i]) {
                movimento -= 3;
                printf("=> AMALDICOADO! Movimento reduzido em 3 (Final: %d).\n", movimento);
                amaldicoado[i] = 0; 
            }

            // REGRA 1: Movimento final igual a 3
            if (movimento == 3) {
                if (pos[i] <= 5) {
                    printf("=> REGRA 1! Movimento final 3 na primeira fileira. Volta pro inicio!\n");
                    pos[i] = 1;
                } else {
                    printf("=> REGRA 1! Movimento final 3. Volta 5 casas!\n");
                    pos[i] -= 5;
                }
            } else {
                pos[i] += movimento;
                if (pos[i] < 1) pos[i] = 1;
                if (pos[i] > 25) pos[i] = 25;

                // REGRA 2: Casa 24 volta pro início
                if (pos[i] == 24) {
                    printf("=> REGRA 2! Caiu na casa 24. Volta para o inicio!\n");
                    pos[i] = 1;
                }

                // REGRA 4: Disputa de dados na mesma casa
                if (pos[i] != 1 && pos[i] != 25) {
                    for (int j = 0; j < 3; j++) {
                        if (i != j && pos[i] == pos[j]) {
                            printf("=> REGRA 4! DISPUTA DE DADOS ENTRE %s E %s!\n", nomes[i], nomes[j]);
                            int d1 = rand() % 6 + 1;
                            int d2 = rand() % 6 + 1;
                            printf("   %s tirou %d | %s tirou %d\n", nomes[i], d1, nomes[j], d2);
                            
                            if (d1 > d2) {
                                printf("   %s venceu! %s foi AMALDICOADO!\n", nomes[i], nomes[j]);
                                amaldicoado[j] = 1;
                            } else if (d2 > d1) {
                                printf("   %s venceu! %s foi AMALDICOADO!\n", nomes[j], nomes[i]);
                                amaldicoado[i] = 1;
                            } else {
                                printf("   Empate! Ninguem foi amaldicoado.\n");
                            }
                            break; 
                        }
                    }
                }
            }

            if (pos[i] >= 25) {
                vencedor = i;
                break;
            }
        }
    }

    desenharTabuleiro(pos);
    printf("\n*** %s VENCEU O JOGO CHEGANDO NA CASA 25! ***\n", nomes[vencedor]);

    return 0;
}
