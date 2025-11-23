#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_ITENS 10

typedef struct {
    char nome[50];
    char tipo[50];
    int quantidade;
    int prioridade;
} Item;

typedef enum {
    ORDENAR_NOME = 1,
    ORDENAR_TIPO,
    ORDENAR_PRIORIDADE
} CriterioOrdenacao;

Item mochila[MAX_ITENS];
int numItens = 0;
int comparacoes = 0;
bool ordenadaPorNome = false;

void limparTela() {
    for (int i = 0; i < 50; i++)
        printf("\n");
}

void exibirMenu() {
    printf("\n======= CODIGO DA ILHA – NIVEL MESTRE =======\n");
    printf("Itens cadastrados: %d/%d\n", numItens, MAX_ITENS);
    printf("Ordenada por nome? %s\n", ordenadaPorNome ? "SIM" : "NAO");
    printf("---------------------------------------------\n");
    printf("1. Adicionar item\n");
    printf("2. Remover item\n");
    printf("3. Listar itens\n");
    printf("4. Ordenar itens\n");
    printf("5. Busca binária por nome\n");
    printf("0. Sair\n");
    printf("Escolha: ");
}

void inserirItem() {
    if (numItens == MAX_ITENS) {
        printf("Mochila cheia!\n");
        return;
    }

    Item novo;

    printf("Nome: ");
    scanf(" %49[^\n]", novo.nome);

    printf("Tipo: ");
    scanf(" %49[^\n]", novo.tipo);

    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);

    do {
        printf("Prioridade (1 a 5): ");
        scanf("%d", &novo.prioridade);
    } while (novo.prioridade < 1 || novo.prioridade > 5);

    mochila[numItens++] = novo;
    ordenadaPorNome = false;

    printf("Item adicionado!\n");
}

void removerItem() {
    if (numItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    char nome[50];
    printf("Digite o nome do item para remover: ");
    scanf(" %49[^\n]", nome);

    for (int i = 0; i < numItens; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            for (int j = i; j < numItens - 1; j++)
                mochila[j] = mochila[j + 1];

            numItens--;
            ordenadaPorNome = false;

            printf("Item removido!\n");
            return;
        }
    }

    printf("Item não encontrado.\n");
}

void listarItens() {
    if (numItens == 0) {
        printf("Mochila vazia!\n");
        return;
    }

    printf("\n======= ITENS DA MOCHILA =======\n");
    printf("%-20s %-15s %-10s %-10s\n", "Nome", "Tipo", "Qtd", "Prioridade");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < numItens; i++) {
        printf("%-20s %-15s %-10d %-10d\n",
               mochila[i].nome,
               mochila[i].tipo,
               mochila[i].quantidade,
               mochila[i].prioridade);
    }
}

int comparar(Item a, Item b, CriterioOrdenacao criterio) {
    comparacoes++;

    if (criterio == ORDENAR_NOME)
        return strcmp(a.nome, b.nome);

    if (criterio == ORDENAR_TIPO)
        return strcmp(a.tipo, b.tipo);

    if (criterio == ORDENAR_PRIORIDADE)
        return b.prioridade - a.prioridade;

    return 0;
}

void insertionSort(CriterioOrdenacao criterio) {
    comparacoes = 0;

    for (int i = 1; i < numItens; i++) {
        Item chave = mochila[i];
        int j = i - 1;

        while (j >= 0 && comparar(chave, mochila[j], criterio) < 0) {
            mochila[j + 1] = mochila[j];
            j--;
        }

        mochila[j + 1] = chave;
    }
}

void menuDeOrdenacao() {
    printf("Escolha o critério:\n");
    printf("1. Nome\n");
    printf("2. Tipo\n");
    printf("3. Prioridade\n");
    printf("Escolha: ");

    int opc;
    scanf("%d", &opc);

    if (opc < 1 || opc > 3) {
        printf("Opção invalida!\n");
        return;
    }

    insertionSort((CriterioOrdenacao)opc);

    printf("Itens ordenados! Comparaçoes: %d\n", comparacoes);

    if (opc == ORDENAR_NOME)
        ordenadaPorNome = true;
    else
        ordenadaPorNome = false;
}

void buscaBinariaPorNome() {
    if (!ordenadaPorNome) {
        printf("A mochila deve estar ordenada por nome!\n");
        return;
    }

    char nome[50];
    printf("Digite o nome do item: ");
    scanf(" %49[^\n]", nome);

    int ini = 0, fim = numItens - 1;

    while (ini <= fim) {
        int meio = (ini + fim) / 2;

        int cmp = strcmp(nome, mochila[meio].nome);

        if (cmp == 0) {
            printf("\nItem encontrado:\n");
            printf("Nome: %s\n", mochila[meio].nome);
            printf("Tipo: %s\n", mochila[meio].tipo);
            printf("Quantidade: %d\n", mochila[meio].quantidade);
            printf("Prioridade: %d\n", mochila[meio].prioridade);
            return;
        }

        if (cmp < 0)
            fim = meio - 1;
        else
            ini = meio + 1;
    }

    printf("Item nao encontrado.\n");
}

int main() {
    int opcao;

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparTela();

        switch (opcao) {
            case 1: inserirItem(); break;
            case 2: removerItem(); break;
            case 3: listarItens(); break;
            case 4: menuDeOrdenacao(); break;
            case 5: buscaBinariaPorNome(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
