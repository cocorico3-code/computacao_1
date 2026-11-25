#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Cria o arquivo com os dados de exemplo
    FILE *arquivo = fopen("notas.csv", "w");
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo.\n");
        return 1;
    }

    fprintf(arquivo, "Notas da disciplina INF71A ao final de 2024/1\n");
    fprintf(arquivo, "Luisa Fernanda, 7.8, 4.4, 6.5\n");
    fprintf(arquivo, "Pedro Henrique, 2.2, 9.5, 8.0\n");
    fprintf(arquivo, "Vitor Colatusso, 5.4, 10, 5.5\n");
    fprintf(arquivo, "Agatha Helena, 5.6, 7.7, 9.0\n");
    fclose(arquivo);

    // Reabre o arquivo criado para leitura
    arquivo = fopen("notas.csv", "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    char linha[512];
    double soma_turma = 0.0;
    int total_alunos = 0;

    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        char *nome = strtok(linha, ",");
        if (nome == NULL) continue;

        double soma_aluno = 0.0;
        int qtd_notas = 0;
        char *campo = strtok(NULL, ",");

        while (campo != NULL) {
            soma_aluno += atof(campo);
            qtd_notas++;
            campo = strtok(NULL, ",");
        }

        if (qtd_notas > 0) {
            double media = soma_aluno / qtd_notas;
            printf("%s: %.2f\n", nome, media);

            soma_turma += media;
            total_alunos++;
        }
    }

    if (total_alunos > 0) {
        printf("\nMedia da turma: %.2f\n", soma_turma / total_alunos);
    }

    fclose(arquivo);
    return 0;
}
