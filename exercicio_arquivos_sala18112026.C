#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    FILE *arquivo;
    char palavra[100];
    char letra;
    int contagem = 0;

    arquivo = fopen("palavras.txt", "w");
    if (arquivo == NULL) {
        printf("Erro: Não foi possível criar o arquivo.\n");
        return 1;
    }

    while (1) {
        printf("Digite uma palavra (ou 'fim' para encerrar): ");
        
        if (fgets(palavra, sizeof(palavra), stdin) != NULL) {
            palavra[strcspn(palavra, "\n")] = '\0';

            if (strcmp(palavra, "fim") == 0) {
                break;
            }

            fprintf(arquivo, "%s\n", palavra);
        }
    }
    
    fclose(arquivo);

    printf("Digite a letra para contar as palavras que começam com ela: ");
    scanf(" %c", &letra);
    
    letra = tolower(letra);

    arquivo = fopen("palavras.txt", "r");
    if (arquivo == NULL) {
        printf("Erro: Não foi possível abrir o arquivo para leitura.\n");
        return 1;
    }

    while (fscanf(arquivo, "%s", palavra) != EOF) {
        if (tolower(palavra[0]) == letra) {
            contagem++;
        }
    }

    fclose(arquivo);

    printf("Número de palavras que começam com '%c': %d\n", letra, contagem);

    return 0;
}
