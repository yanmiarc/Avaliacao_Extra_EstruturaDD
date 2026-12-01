#include <stdio.h>
#include <stdlib.h>

#define M 23

typedef struct No {
    int chave;
    char nome[50];
    struct No *prox;
} No;

typedef struct {
    No *tabela[M];
    int n; /* total de chaves armazenadas */
} TabelaHash;

void inicializar(TabelaHash *t) {
    int i;
    for (i = 0; i < M; i++)
        t->tabela[i] = NULL;
    t->n = 0;
}

/* Metodo da divisao. Trata chave negativa para o endereco ficar em [0, M-1] */
int hash(int x) {
    int r = x % M;
    if (r < 0)
        r = r + M;
    return r;
}

/* Busca a chave na lista do endereco base h(x) */
No *buscar(TabelaHash *t, int chave) {
    No *p = t->tabela[hash(chave)];
    while (p != NULL) {
        if (p->chave == chave)
            return p;
        p = p->prox;
    }
    return NULL;
}

/* Insere no inicio da lista do endereco base. Nao aceita chave repetida */
int inserir(TabelaHash *t, int chave, const char *nome) {
    if (buscar(t, chave) != NULL) {
        printf("A chave %d ja existe.\n", chave);
        return 0;
    }

    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro: memoria insuficiente.\n");
        return 0;
    }
    novo->chave = chave;
    snprintf(novo->nome, sizeof(novo->nome), "%s", nome);

    int endereco = hash(chave);
    novo->prox = t->tabela[endereco];
    t->tabela[endereco] = novo;
    t->n++;
    return 1;
}

/* Remove a chave da lista do endereco base */
int remover(TabelaHash *t, int chave) {
    int endereco = hash(chave);
    No *ant = NULL;
    No *p = t->tabela[endereco];

    while (p != NULL && p->chave != chave) {
        ant = p;
        p = p->prox;
    }
    if (p == NULL)
        return 0; /* nao encontrou */

    if (ant == NULL)
        t->tabela[endereco] = p->prox; /* era o primeiro da lista */
    else
        ant->prox = p->prox;

    free(p);
    t->n--;
    return 1;
}

void imprimir(TabelaHash *t) {
    int i;
    No *p;
    printf("Total de chaves: %d | m = %d | fator de carga = %.2f\n",
           t->n, M, (float)t->n / M);
    for (i = 0; i < M; i++) {
        printf("[%2d]", i);
        for (p = t->tabela[i]; p != NULL; p = p->prox)
            printf(" -> %d (%s)", p->chave, p->nome);
        printf("\n");
    }
}

void liberar(TabelaHash *t) {
    int i;
    for (i = 0; i < M; i++) {
        No *p = t->tabela[i];
        while (p != NULL) {
            No *aux = p;
            p = p->prox;
            free(aux);
        }
        t->tabela[i] = NULL;
    }
    t->n = 0;
}

/* Insere chaves que colidem para mostrar o encadeamento */
void demonstrarColisoes(TabelaHash *t) {
    int chaves[] = {5, 28, 51, 10, 33, 100, 46, 69, 7};
    int qtd = sizeof(chaves) / sizeof(chaves[0]);
    char nome[50];
    int i;

    for (i = 0; i < qtd; i++) {
        snprintf(nome, sizeof(nome), "item %d", chaves[i]);
        if (inserir(t, chaves[i], nome))
            printf("Inserido %d -> h(%d) = %d mod %d = %d\n",
                   chaves[i], chaves[i], chaves[i], M, hash(chaves[i]));
    }
    printf("\n5, 28 e 51 colidem no endereco 5; 10 e 33 no 10; 46 e 69 no 0.\n");
}

int main(void) {
    TabelaHash t;
    int opcao, chave;
    char nome[50];
    No *encontrado;

    inicializar(&t);

    do {
        printf("\n===== TABELA HASH =====\n", M);
        printf("1 - Inserir\n");
        printf("2 - Buscar\n");
        printf("3 - Remover\n");
        printf("4 - Imprimir tabela\n");
        printf("5 - Demonstrar colisoes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        if (scanf("%d", &opcao) != 1)
            break;

        switch (opcao) {
        case 1:
            printf("Chave (numero inteiro): ");
            scanf("%d", &chave);
            printf("Nome: ");
            scanf(" %49[^\n]", nome);
            if (inserir(&t, chave, nome))
                printf("Inserido no endereco %d.\n", hash(chave));
            break;
        case 2:
            printf("Chave: ");
            scanf("%d", &chave);
            encontrado = buscar(&t, chave);
            if (encontrado != NULL)
                printf("Encontrado no endereco %d: %d - %s\n",
                       hash(chave), encontrado->chave, encontrado->nome);
            else
                printf("Chave %d nao encontrada.\n", chave);
            break;
        case 3:
            printf("Chave: ");
            scanf("%d", &chave);
            if (remover(&t, chave))
                printf("Chave %d removida.\n", chave);
            else
                printf("Chave %d nao encontrada.\n", chave);
            break;
        case 4:
            imprimir(&t);
            break;
        case 5:
            demonstrarColisoes(&t);
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberar(&t);
    return 0;
}
