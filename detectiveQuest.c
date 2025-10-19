#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para a BST de pistas
typedef struct Pista
{
    char descricao[100];
    struct Pista *esquerda;
    struct Pista *direita;
} Pista;

// Estrutura da sala da mansão
typedef struct Sala
{
    char nome[50];
    char pista[100]; // Pista associada à sala
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Variavel global para a arvore de pistas
Pista *arvorePistas = NULL;

// Função para criar uma nova sala
Sala *criarSala(const char *nome, const char *pista)
{
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    strcpy(novaSala->nome, nome);
    if (pista != NULL)
    {
        strcpy(novaSala->pista, pista);
    }
    else
    {
        strcpy(novaSala->pista, ""); // Sala sem pista
    }
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Função para inserir uma pista na BST
Pista *inserirPista(Pista *raiz, const char *descricao)
{
    if (raiz == NULL)
    {
        Pista *novaPista = (Pista *)malloc(sizeof(Pista));
        strcpy(novaPista->descricao, descricao);
        novaPista->esquerda = NULL;
        novaPista->direita = NULL;
        printf("Pista coletada: %s\n", descricao);
        return novaPista;
    }

    // Comparação alfabética para inserir na BST
    int comparacao = strcmp(descricao, raiz->descricao);

    if (comparacao < 0)
    {
        raiz->esquerda = inserirPista(raiz->esquerda, descricao);
    }
    else if (comparacao > 0)
    {
        raiz->direita = inserirPista(raiz->direita, descricao);
    }
    return raiz;
}

// Função para exibir as pistas em ordem alfabética
void exibirPistasEmOrdem(Pista *raiz)
{
    if (raiz != NULL)
    {
        exibirPistasEmOrdem(raiz->esquerda);
        printf("%s\n", raiz->descricao);
        exibirPistasEmOrdem(raiz->direita);
    }
}

// Função para explorar salas e coletar pistas
void explorarSalasComPistas(Sala *atual)
{
    char opcao;

    while (1)
    {
        printf("\nVocê está na: %s\n", atual->nome);

        // Verificar se há pista nesta sala e coletá-la
        if (strlen(atual->pista) > 0)
        {
            printf("Pista disponível nesta sala!\n");
            arvorePistas = inserirPista(arvorePistas, atual->pista);
            // Remover a pista da sala após coleta (para não coletar repetidamente)
            strcpy(atual->pista, "");
        }

        // Verifica se é um nó folha
        if (atual->esquerda == NULL && atual->direita == NULL)
        {
            printf("\nVocê chegou a um cômodo sem saídas!\n");
            printf("Voltando ao Hall de Entrada...\n");
            break;
        }

        // Mostra opções disponiveis
        printf("\nEscolha um caminho:\n");
        if (atual->esquerda != NULL)
            printf("(e) Esquerda - %s\n", atual->esquerda->nome);
        if (atual->direita != NULL)
            printf("(d) Direita - %s\n", atual->direita->nome);
        printf("(s) Sair da exploração\n");
        printf("(p) Ver pistas coletadas\n");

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
        case 'p':
            printf("\n=== PISTAS COLETADAS ===\n");
            if (arvorePistas == NULL)
            {
                printf("Nenhuma pista coletada ainda.\n");
            }
            else
            {
                exibirPistasEmOrdem(arvorePistas);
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

// Liberar a memória
void liberarArvorePistas(Pista *raiz)
{
    if (raiz != NULL)
    {
        liberarArvorePistas(raiz->esquerda);
        liberarArvorePistas(raiz->direita);
        free(raiz);
    }
}

void liberarArvoreSalas(Sala *raiz)
{
    if (raiz != NULL)
    {
        liberarArvoreSalas(raiz->esquerda);
        liberarArvoreSalas(raiz->direita);
        free(raiz);
    }
}


int main()
{
    printf("=== Detective Quest - Caçada por Pistas ===\n");
    printf("Explore a mansão e colete pistas para resolver o mistério!\n\n");

    // Montagem do mapa da mansão com pistas
    Sala *hall = criarSala("Hall de Entrada", "A porta principal estava trancada por dentro");
    Sala *salaEstar = criarSala("Sala de Estar", "Um relógio parou às 23:45");
    Sala *cozinha = criarSala("Cozinha", "Faca desaparecida do bloco de facas");
    Sala *biblioteca = criarSala("Biblioteca", "Livro sobre venenos aberto na página 142");
    Sala *jardim = criarSala("Jardim", "Pegadas de barro levam até a janela");
    Sala *quarto = criarSala("Quarto Principal", "Carta rasgada no cesto de lixo");
    Sala *escritorio = criarSala("Escritório", "Documento importante sumiu da gaveta");
    Sala *porao = criarSala("Porão", "Cheiro forte de produtos químicos");
    Sala *lavanderia = criarSala("Lavanderia", "Manchas escuras no uniforme do mordomo");


    hall->esquerda = salaEstar;
    hall->direita = biblioteca;

    salaEstar->esquerda = cozinha;
    salaEstar->direita = jardim;

    biblioteca->esquerda = quarto;
    biblioteca->direita = escritorio;

    cozinha->esquerda = porao;
    jardim->direita = lavanderia;

    // Inicia a exploração a partir do Hall
    explorarSalasComPistas(hall);

    // Exibir relatório final de pistas
    printf("\n === RELATÓRIO FINAL DE PISTAS ===\n");
    printf("Pistas coletadas em ordem alfabética:\n\n");
    if (arvorePistas == NULL)
    {
        printf("Nenhuma pista foi coletada.\n");
    }
    else
    {
        exibirPistasEmOrdem(arvorePistas);
    }

    printf("\n Total de pistas coletadas: ");
  
    if (arvorePistas != NULL)
    {
        printf("Algumas pistas importantes!\n");
    }
    else
    {
        printf("Nenhuma.\n");
    }

    printf("\nObrigado por jogar Detective Quest!\n");

    // Liberação de memória
    liberarArvoreSalas(hall);
    liberarArvoreSalas(salaEstar);
    liberarArvoreSalas(cozinha);
    liberarArvoreSalas(biblioteca);
    liberarArvoreSalas(jardim);
    liberarArvoreSalas(quarto);
    liberarArvoreSalas(escritorio);
    liberarArvoreSalas(porao);
    liberarArvoreSalas(lavanderia);
    liberarArvorePistas(arvorePistas);

    return 0;
}