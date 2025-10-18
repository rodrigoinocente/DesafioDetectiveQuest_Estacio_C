#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura da sala
typedef struct Sala
{
    char nome[50];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Criar uma nova sala
Sala *criarSala(const char *nome)
{
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Explorar as salas
void explorarSalas(Sala *atual)
{
    char opcao;

    while (1)
    {
        printf("\nVocê está na: %s\n", atual->nome);

        // Verifca se e um nó folha
        if (atual->esquerda == NULL && atual->direita == NULL)
        {
            printf("Você chegou a um cômodo sem saídas!\n");
            break;
        }

        // Mostra opções disponiveis
        printf("Escolha um caminho:\n");
        if (atual->esquerda != NULL)
            printf("(e) Esquerda\n");
        if (atual->direita != NULL)
            printf("(d) Direita\n");
        printf("(s) Sair\n");
        printf("Escolha uma opção: ");
        scanf(" %c", &opcao);

        switch (opcao)
        {
        case 'e':
            if (atual->esquerda != NULL)
            {
                atual = atual->esquerda;
            }
            else
            {
                printf("Não há saída à esquerda!\n");
            }
            break;
        case 'd':
            if (atual->direita != NULL)
            {
                atual = atual->direita;
            }
            else
            {
                printf("Não há saída à direita!\n");
            }
            break;
        case 's':
            printf("Saindo da exploração...\n");
            return;
        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}



int main()
{
    // Montagem do mapa da mansão
    Sala *hall = criarSala("Hall de Entrada");
    Sala *salaEstar = criarSala("Sala de Estar");
    Sala *cozinha = criarSala("Cozinha");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *jardim = criarSala("Jardim");
    Sala *quarto = criarSala("Quarto");
    Sala *escritorio = criarSala("Escritório");

    hall->esquerda = salaEstar;
    hall->direita = biblioteca;

    salaEstar->esquerda = cozinha;
    salaEstar->direita = jardim;

    biblioteca->esquerda = quarto;
    biblioteca->direita = escritorio;

    printf("=== Detective Quest ===\n");
    printf("Explore a mansão partindo do Hall de Entrada!\n");

    // Inicia a exploração a partir do Hall
    explorarSalas(hall);

    // Liberação de memória
    free(hall);
    free(salaEstar);
    free(cozinha);
    free(biblioteca);
    free(jardim);
    free(quarto);
    free(escritorio);

    return 0;
}