#include <stdio.h>

#define MAX 100

typedef struct {
    int prioridade;
    char descricao[50];
} Item;

typedef struct {
    Item info[MAX];
    int n; /* total de elementos */
} Heap;

void inicializar(Heap *h) {
    h->n = 0;
}

void trocar(Item *a, Item *b) {
    Item aux = *a;
    *a = *b;
    *b = aux;
}

/* Sobe o elemento da posicao i enquanto ele for menor que o pai */
void subir(int i, Item info[]) {
    if (i > 0) { /* a raiz (i = 0) nao tem pai */
        int j = (i - 1) / 2; /* pai */
        if (info[i].prioridade < info[j].prioridade) {
            trocar(&info[i], &info[j]);
            subir(j, info);
        }
    }
}

/* Desce o elemento da posicao i enquanto algum filho for menor que ele */
void descer(int i, int n, Item info[]) {
    int j = 2 * i + 1; /* filho esquerdo */
    if (j < n) { /* filho esquerdo existe */
        if (j + 1 < n) { /* filho direito existe */
            if (info[j + 1].prioridade < info[j].prioridade)
                j = j + 1; /* escolhe o menor dos dois filhos */
        }
        if (info[j].prioridade < info[i].prioridade) {
            trocar(&info[i], &info[j]);
            descer(j, n, info);
        }
    }
}

/* Insere no final do array e sobe */
int inserir(Heap *h, Item x) {
    if (h->n < MAX) {
        h->info[h->n] = x;
        subir(h->n, h->info);
        h->n = h->n + 1;
        return 1;
    }
    printf("Overflow: a heap esta cheia.\n");
    return 0;
}

/* Remove a raiz: o ultimo elemento vai para a raiz e desce */
int remover(Heap *h, Item *removido) {
    if (h->n > 0) {
        *removido = h->info[0];
        h->n = h->n - 1;
        h->info[0] = h->info[h->n];
        descer(0, h->n, h->info);
        return 1;
    }
    printf("Underflow: a heap esta vazia.\n");
    return 0;
}

/* Retorna o elemento de menor prioridade sem remover */
int consultarMinimo(Heap *h, Item *x) {
    if (h->n > 0) {
        *x = h->info[0];
        return 1;
    }
    return 0;
}

/* Diminuir a prioridade faz o elemento subir
   e aumentar faz o elemento descer */
int alterarPrioridade(Heap *h, int i, int novaPrioridade) {
    if (i < 0 || i >= h->n) {
        printf("Posicao invalida.\n");
        return 0;
    }
    int antiga = h->info[i].prioridade;
    h->info[i].prioridade = novaPrioridade;
    if (novaPrioridade < antiga)
        subir(i, h->info);
    else
        descer(i, h->n, h->info);
    return 1;
}

/* Constroi a heap arranjando so os nos internos, do ultimo ate a raiz: O(n) */
void arranjar(Heap *h) {
    int i;
    for (i = h->n / 2 - 1; i >= 0; i--)
        descer(i, h->n, h->info);
}

void imprimir(Heap *h) {
    int i;
    if (h->n == 0) {
        printf("Heap vazia.\n");
        return;
    }
    printf("Pos | Prioridade | Descricao\n");
    for (i = 0; i < h->n; i++)
        printf("%3d | %10d | %s\n", i, h->info[i].prioridade, h->info[i].descricao);
}

/* Demonstra a construcao com arranjar() a partir de um array desordenado */
void demonstrarArranjar(void) {
    Heap h;
    int valores[] = {78, 39, 95, 60, 28, 66, 70, 33};
    int qtd = sizeof(valores) / sizeof(valores[0]);
    int i;

    inicializar(&h);
    for (i = 0; i < qtd; i++) {
        h.info[i].prioridade = valores[i];
        snprintf(h.info[i].descricao, sizeof(h.info[i].descricao), "item %d", valores[i]);
    }
    h.n = qtd;

    printf("\nArray antes de arranjar:\n");
    imprimir(&h);
    arranjar(&h);
    printf("\nDepois de arranjar (min heap):\n");
    imprimir(&h);

    printf("\nRemovendo todos (saem em ordem crescente): ");
    Item x;
    while (h.n > 0) {
        remover(&h, &x);
        printf("%d ", x.prioridade);
    }
    printf("\n");
}

int main(void) {
    Heap h;
    Item x;
    int opcao, pos, prioridade;

    inicializar(&h);

    do {
        printf("\n===== MIN HEAP =====\n");
        printf("1 - Inserir\n");
        printf("2 - Remover o minimo\n");
        printf("3 - Consultar o minimo\n");
        printf("4 - Alterar prioridade\n");
        printf("5 - Imprimir heap\n");
        printf("6 - Demonstrar construcao (arranjar)\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        if (scanf("%d", &opcao) != 1)
            break;

        switch (opcao) {
        case 1:
            printf("Prioridade: ");
            scanf("%d", &x.prioridade);
            printf("Descricao: ");
            scanf(" %49[^\n]", x.descricao);
            if (inserir(&h, x))
                printf("Inserido.\n");
            break;
        case 2:
            if (remover(&h, &x))
                printf("Removido: %d - %s\n", x.prioridade, x.descricao);
            break;
        case 3:
            if (consultarMinimo(&h, &x))
                printf("Minimo: %d - %s\n", x.prioridade, x.descricao);
            else
                printf("Heap vazia.\n");
            break;
        case 4:
            imprimir(&h);
            printf("Posicao do elemento: ");
            scanf("%d", &pos);
            printf("Nova prioridade: ");
            scanf("%d", &prioridade);
            if (alterarPrioridade(&h, pos, prioridade))
                printf("Prioridade alterada.\n");
            break;
        case 5:
            imprimir(&h);
            break;
        case 6:
            demonstrarArranjar();
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    return 0;
}
