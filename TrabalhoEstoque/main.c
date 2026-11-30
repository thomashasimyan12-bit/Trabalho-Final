\\Trabalho Final 10 Pontos Thomas de oliveira hasimyan\\

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUTOS 200
#define TAM_NOME 50
#define ESTOQUE_MINIMO 5
#define ARQUIVO "estoque.dat"

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    int quantidade;
    float preco;
} Produto;

static Produto estoque[MAX_PRODUTOS];
static int total = 0;

/* ---------- Funcoes auxiliares ---------- */

void lerTexto(const char *msg, char *dest, int tam) {
    printf("%s", msg);
    if (fgets(dest, tam, stdin) == NULL) {
        dest[0] = '\0';
        return;
    }
    dest[strcspn(dest, "\n")] = '\0';
}

int lerInt(const char *msg) {
    char buf[64];
    char *fim;
    long valor;
    while (1) {
        printf("%s", msg);
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        valor = strtol(buf, &fim, 10);
        if (fim != buf && (*fim == '\n' || *fim == '\0')) return (int)valor;
        printf("Valor invalido. Digite um numero inteiro.\n");
    }
}

float lerFloat(const char *msg) {
    char buf[64];
    char *fim;
    float valor;
    while (1) {
        printf("%s", msg);
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        /* aceita virgula como separador decimal */
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.';
        valor = strtof(buf, &fim);
        if (fim != buf && (*fim == '\n' || *fim == '\0')) return valor;
        printf("Valor invalido. Digite um numero (ex: 4.50).\n");
    }
}

/* ---------- continuidade ---------- */

void salvar(void) {
    FILE *f = fopen(ARQUIVO, "wb");
    if (!f) {
        printf("Erro ao salvar o arquivo!\n");
        return;
    }
    fwrite(&total, sizeof(int), 1, f);
    fwrite(estoque, sizeof(Produto), total, f);
    fclose(f);
}

void carregar(void) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (!f) return; /* primeira execucao: arquivo ainda nao existe */
    if (fread(&total, sizeof(int), 1, f) != 1 || total < 0 || total > MAX_PRODUTOS) {
        total = 0;
    } else if (fread(estoque, sizeof(Produto), total, f) != (size_t)total) {
        total = 0;
    }
    fclose(f);
}

/* ---------- andamento do estoque ---------- */

int buscarIndice(int codigo) {
    for (int i = 0; i < total; i++)
        if (estoque[i].codigo == codigo) return i;
    return -1;
}

void cadastrar(void) {
    if (total >= MAX_PRODUTOS) {
        printf("Estoque cheio!\n");
        return;
    }
    Produto p;
    p.codigo = lerInt("Codigo: ");
    if (buscarIndice(p.codigo) != -1) {
        printf("Ja existe um produto com esse codigo.\n");
        return;
    }
    lerTexto("Nome: ", p.nome, TAM_NOME);
    do {
        p.quantidade = lerInt("Quantidade inicial: ");
        if (p.quantidade < 0) printf("A quantidade nao pode ser negativa.\n");
    } while (p.quantidade < 0);
    do {
        p.preco = lerFloat("Preco unitario (R$): ");
        if (p.preco < 0) printf("O preco nao pode ser negativo.\n");
    } while (p.preco < 0);

    estoque[total++] = p;
    salvar();
    printf("Produto cadastrado com sucesso!\n");
}

void listar(void) {
    if (total == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    float valorTotal = 0;
    printf("\n%-8s %-30s %10s %12s\n", "CODIGO", "NOME", "QTD", "PRECO (R$)");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-8d %-30s %10d %12.2f%s\n",
               estoque[i].codigo, estoque[i].nome,
               estoque[i].quantidade, estoque[i].preco,
               estoque[i].quantidade <= ESTOQUE_MINIMO ? "  <- ESTOQUE BAIXO" : "");
        valorTotal += estoque[i].quantidade * estoque[i].preco;
    }
    printf("--------------------------------------------------------------\n");
    printf("Valor total em estoque: R$ %.2f\n", valorTotal);
}

void buscar(void) {
    int codigo = lerInt("Codigo do produto: ");
    int i = buscarIndice(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    printf("\nCodigo: %d\nNome: %s\nQuantidade: %d\nPreco: R$ %.2f\n",
           estoque[i].codigo, estoque[i].nome,
           estoque[i].quantidade, estoque[i].preco);
}

void entrada(void) {
    int codigo = lerInt("Codigo do produto: ");
    int i = buscarIndice(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    int qtd = lerInt("Quantidade recebida: ");
    if (qtd <= 0) {
        printf("Quantidade invalida.\n");
        return;
    }
    estoque[i].quantidade += qtd;
    salvar();
    printf("Entrada registrada. Novo estoque de %s: %d\n",
           estoque[i].nome, estoque[i].quantidade);
}

void saida(void) {
    int codigo = lerInt("Codigo do produto: ");
    int i = buscarIndice(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    int qtd = lerInt("Quantidade vendida: ");
    if (qtd <= 0) {
        printf("Quantidade invalida.\n");
        return;
    }
    if (qtd > estoque[i].quantidade) {
        printf("Estoque insuficiente! Disponivel: %d\n", estoque[i].quantidade);
        return;
    }
    estoque[i].quantidade -= qtd;
    salvar();
    printf("Venda registrada. Total: R$ %.2f\n", qtd * estoque[i].preco);
    if (estoque[i].quantidade <= ESTOQUE_MINIMO)
        printf("ATENCAO: estoque baixo de %s (%d unidades)!\n",
               estoque[i].nome, estoque[i].quantidade);
}

void remover(void) {
    int codigo = lerInt("Codigo do produto a remover: ");
    int i = buscarIndice(codigo);
    if (i == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    for (int j = i; j < total - 1; j++)
        estoque[j] = estoque[j + 1];
    total--;
    salvar();
    printf("Produto removido.\n");
}

/* ---------- principal ---------- */

float main(void) {
    int opcao;
    carregar();

    do {
        printf("\n===== ESTOQUE DO MERCADO =====\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Buscar produto\n");
        printf("4 - Entrada de mercadoria\n");
        printf("5 - Saida (venda)\n");
        printf("6 - Remover produto\n");
        printf("0 - Sair\n");
        opcao = lerInt("Escolhe: ");

        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: listar();    break;
            case 3: buscar();    break;
            case 4: entrada();   break;
            case 5: saida();     break;
            case 6: remover();   break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 2);

    return 0;
}
