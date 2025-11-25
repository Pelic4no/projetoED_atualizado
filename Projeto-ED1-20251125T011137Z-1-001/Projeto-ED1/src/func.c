#include<stdio.h>
#include<stdlib.h>
#include "../include/func.h"

// Cria um novo item, já inserindo os elementos dentro dele
Item *aloca_item(int id, char *nome, float valor)
{
    Item *new = NULL;
    new = (Item*) malloc(sizeof(Item));

    if(new)
    {
        int i;

        new->id = id;
        new->valor = valor;
        new->prox = NULL;

        for(i=0; i<STRLEN; i++)
        {
            *(new->nome+i) = *(nome+i);
        }
    }

    return new;
}

// Inicia o catálogo
void i_catalog(const char *dir, Catalogo *catalogo)
{
    FILE *produtos; // Ponteiro do arquivo
    Item *produto = NULL; // Produto a ser inserido no catálogo
    
    // Valores para especificar o item
    int id;
    char nome[STRLEN];
    float valor;

    produtos = fopen(dir, "r"); // Abre o arquivo

    // Verifica se o item foi aberto corretamente
    if(!produtos)
    {
        fprintf(stderr, "Erro ao abrir arquivo.\n");
        return;
    }

    // Fará o mapeamento do arquivo enquanto a função retornar maior que 0
    while(fscanf(produtos, "%d %s %f\n", &id, nome, &valor) > 0)
    {
        produto = aloca_item(id, nome, valor); // Insere os dados no item

        // Verifica se o catálogo esteja vazio
        if(catalogo->p_item == NULL)
        {
            catalogo->p_item = produto;
            catalogo->u_item = produto;
        }

        // Caso contrário
        else {
            catalogo->u_item->prox = produto;
            catalogo->u_item = produto;
        }
    }

    fclose(produtos);
}

// Fará a pesquisa do item no catálogo
Item *search_cat(Item *cat, int id, char *desc)
{
    int i, v = 1;

    while(cat != NULL)
    {
        if(id == cat->id)
            break;
        else if(desc != NULL && *desc == *(cat->nome))
        {
            for(i=0; i<STRLEN; i++)
            {
                if(*(cat->nome + i) != *(desc + i))
                {
                    v = 0;
                    break;
                }
            }

            break;
        }

        cat = cat->prox;
    }

    return cat;
}

// Aloca o item do estoque
IEstoque *ie_aloca(int id, int qtd)
{
    IEstoque *new = (IEstoque*) malloc(sizeof(IEstoque));
    
    if(new == NULL) return NULL;

    new->id = id;
    new->qtd = qtd;
    new->prox = NULL;

    return new;
}

// Carrega o estoque na filial correspondente
void *ie_load(Filial *f, int id)
{
    int item_id, f_id, qtd;
    FILE *estoques;
    IEstoque *new = NULL, *aux = NULL;

    estoques = fopen("./src/entradas/estoques_v2.txt", "r");

    while(fscanf(estoques, "%d %d %d\n", &f_id, &item_id, &qtd) > 0)
    {
        if(f_id == id)
        {
            new = ie_aloca(item_id, qtd);

            if(f->estoque == NULL)
            {
                new->prox = new;
                f->estoque = new;
            }
            else {
                aux = f->estoque;

                while(aux->prox != f->estoque)
                    aux = aux->prox;
                
                aux->prox = new;
                new->prox = f->estoque;
                f->estoque = new;
            }
        }
    }

    fclose(estoques);
}

// Aloca a filial
Filial *f_aloc(int id, char *nome)
{
    int i;
    Filial *new = (Filial*) malloc(sizeof(Filial));

    if(new == NULL) return NULL;

    new->id = id;
    new->estoque = NULL;

    for(i=0; i<STRLEN; i++)
        *(new->nome + i) = *(nome + i);
    
    return new;
}

Carrinho *c_aloc()
{
    Carrinho *new = (Carrinho*) malloc(sizeof(Carrinho));

    if(new == NULL) return NULL;

    new->total = 0;
    new->itens = NULL;

    return new;
}

// Insere item no carrinho
void inserirItemCarrinho(Carrinho *car, Catalogo *cat, int cod, int qtd, FILE *log)
{
    Item *p = search_cat(cat->p_item, cod, NULL);
    if(!p)
    {
        printf("\nProduto %d não encontrado no catálogo.\n", cod);
        return;
    }
    
    ICarrinho *item = car->itens;
    while(item)
    {
        if(item->id == cod)
        {
            item->qtd += qtd;
            car->total += qtd * p->valor;
            printf("\nProduto %d atualizado no carrinho (Qtd: %d).\n", cod, item->qtd);
            return;
        }
        item = item->prox;
    }

    ICarrinho *novo = (ICarrinho*) malloc(sizeof(ICarrinho));
    novo->id = cod;
    novo->qtd = qtd;
    novo->valor = p->valor;
    novo->prox = car->itens;
    car->itens = novo;

    car->total += qtd * p->valor;
    printf("\nProduto %d inserido no carrinho (Qtd: %d).\n", cod, qtd);
}

// Remove item do carrinho
void removerItemCarrinho(Carrinho *car, int cod, int qtd, FILE *log)
{
    ICarrinho *item = car->itens;
    ICarrinho *anterior = NULL;

    while(item)
    {
        if(item->id == cod)
        {
            if(item->qtd <= qtd)
            {
                car->total -= item->qtd * item->valor;
                if(!anterior)
                    car->itens = item->prox;
                else
                    anterior->prox = item->prox;
                 free(item);
                printf("\nProduto %d removido do carrinho.\n", cod);
                return;
            }
            else
            {
                item->qtd =(item->qtd) - qtd;
                car->total =(car->total)- (qtd * item->valor);
                printf("\nProduto %d atualizado no carrinho (Qtd: %d).\n", cod, item->qtd);
                return;
            }
        }
        anterior = item;
        item = item->prox;
    }

    printf("\nProduto %d não encontrado no carrinho.\n", cod);
}

// Mostra carrinho
void mostrarCarrinho(Carrinho *car)
{
    printf("\nItens no carrinho\n");
    ICarrinho *item = car->itens;

    if(!item)
    {
        printf("Carrinho vazio.\n");
        return;
    }

    while(item)
    {
        printf("\nProduto %d\nQuantidade: %d\nPreço: %.2f\nSubtotal: %.2f\n",item->id, item->qtd, item->valor, item->qtd * item->valor);
        item = item->prox;
    }

    printf("\nTotal: %.2f\n", car->total);
}

// Limpa carrinho
void limparCarrinho(Carrinho *car)
{
    ICarrinho *item = car->itens;
    while(item)
    {
        ICarrinho *prox = item->prox;
        free(item);
        item = prox;
    }
    car->itens = NULL;
    car->total = 0.0;
    printf("\nCarrinho limpo.\n");
}


// Inicia a base de dados
DBLojas *db_aloc()
{
    DBLojas *new = (DBLojas*) malloc(sizeof(DBLojas));

    if(new == NULL) return NULL;

    new->prim = NULL;
    new->ult = NULL;

    return new;
}

// Carrega as filiais na base de dados
void load_db(const char *dir, DBLojas *db)
{
    FILE *info;

    Filial *new = NULL;

    int id;
    char nome[STRLEN];
    char linha[256];

    info = fopen(dir, "r");

    if(!info) fprintf(stderr, "\nNão foi possível abrir o arquivo.");
    
    while(fgets(linha, sizeof(linha), info))
    {
        if(sscanf(linha, "%d %[^\n]", &id, nome) == 2)
        {
            new = f_aloc(id, nome);
            ie_load(new, new->id);
            if(db->prim == NULL)
            {
                db->prim = new;
                db->ult = new;
            }
            else {

                db->ult->prox = new;
                db->ult = new;
            }
        }
    }
}

/* Funções do programa
   
   As funções a seguir são as funções de controle do programa,
   por exemplo a função 1 (carrega), que irá carregar todos os
   dados do programa, e assim por diante
*/

void carrega(Catalogo *cat, DBLojas *db)
{
    /* Carrega os arquivos e os dados necessários,
       para o caso de não carregar, o programa
       voltará ao início, exibindo qual dos dados
       não foi carregado.
    */
    i_catalog("./src/entradas/produtos_v2.txt", cat);
    load_db("./src/entradas/filiais_v2.txt", db);
    if(db->prim == NULL || cat->p_item == NULL)
    {
        printf("\nERRO: Não foi possível carregar os arquivos.");
        return;
    }
    else
        printf("\nArquivos carregados com sucesso!\n");
}

void pesquisa(Item *cat)
{
    int opt, id;
    char nome[STRLEN];
    Item *i_enc = NULL;

    printf("\nComo deseja realizar a pesquisa?\n");
    printf("\n[1] Código\n[2] Nome/descrição\n[3] Ambos\n");
    printf("\nDigite aqui: ");
    scanf("%d", &opt);

    switch(opt)
    {
        case 1:
            {
                printf("\nDigite aqui o código do item: ");
                scanf("%d", &id);

                i_enc = search_cat(cat, id, NULL);
            } break;
        case 2:
            {
                int c;

                printf("\nDigite aqui o nome do item: ");
                
                while((c = getchar()) != '\n' && c != EOF){}
                fgets(nome, sizeof(nome), stdin);

                i_enc = search_cat(cat, 0, nome);
            } break;
        case 3:
            {
                printf("\nDigite aqui o código do item: ");
                scanf("%d", &id);

                printf("\nAgora, digite o nome do item: ");
                scanf("%[^\n]", nome);

                i_enc = search_cat(cat, id, nome);
            } break;
        default:
            {
                printf("\nComando não encontrado, tente novamente.\n");
            } break;
    }

    if(i_enc != NULL)
    {
        printf("\nA seguir as informações do produto encontrado:\n");
        printf("\nID do produto: %d\nNome/descrição: %s\nValor: R$%.2f\n", i_enc->id, i_enc->nome, i_enc->valor);
    }
    else {
        printf("\nProduto não encontrado, tente novamente.\n");
    }
}

void carrinho(Carrinho *car, Catalogo *cat, FILE *log)
{
    int opt, id, qtd;
    
    printf("\nSelecione as opções desejadas:\n");
    printf("\n[1] Adicionar ao carrinho\n[2] Remover do carrinho\n[3] Listar itens do carrinho\n");
    printf("\nDigite aqui: ");
    scanf("%d", &opt);

    switch(opt)
    {
        case 1:
            {
                printf("\nDigite aqui o código do produto: ");
                scanf("%d", &id);
                printf("\nAgora, digite a quantidade: ");
                scanf("%d", &qtd);

                inserirItemCarrinho(car, cat, id, qtd, log);
            } break;
        case 2:
            {
                printf("\nDigite aqui o código do produto: ");
                scanf("%d", &id);
                printf("\nAgora, digite a quantidade: ");
                scanf("%d", &qtd);

                removerItemCarrinho(car, id, qtd, log);
            } break;
        case 3:
            {
                mostrarCarrinho(car);
            } break;
    }
}

// Função para verificar disponibilidade do carrinho em todas as filiais
void verifica_dis(Carrinho *car, DBLojas *db, Catalogo *cat)
{
    Filial *filial = db->prim;

    while(filial)
    {
        int apta = 1;
        ICarrinho *item = car->itens;

        printf("\nFilial %d\n%s\n", filial->id, filial->nome);

        while(item)
        {
            IEstoque *e = filial->estoque;
            int disponivel = 0;

            while(e)
            {
                if(e->id == item->id)
                {
                    disponivel = e->qtd;
                    break;
                }
                e = e->prox;
            }

            if(disponivel < item->qtd)
            {
                apta = 0;
                printf("Produto que falta: %d\nQuantidade que falta: %d\n", item->id, item->qtd - disponivel);
            }

            item = item->prox;
        }

        if(apta)
            printf("Filial apta para atender 100%% do carrinho\n");

        filial = filial->prox;
    }
}

// Retorna:
//  1 -> filial atende 100%
//  0 -> filial tem parcialmente (algum item com qtd < pedido)
// -1 -> filial não tem algum produto do pedido
int filial_apta(Carrinho *car, Filial *filial) {
    if (car == NULL || filial == NULL) return -1;
    if (filial->estoque == NULL) return -1; // sem estoque cadastrado

    ICarrinho *item = car->itens;
    while (item != NULL) {
        int encontrado = 0;
        IEstoque *e = filial->estoque;
        // percorre lista circular corretamente
        do {
            if (e->id == item->id) {
                encontrado = 1;
                if (e->qtd < item->qtd) return 0; // produto existe, mas qtd insuficiente
                break;
            }
            e = e->prox;
        } while (e != filial->estoque);

        if (!encontrado) return -1; // produto não encontrado na filial

        item = item->prox;
    }

    return 1; // todos produtos encontrados e com quantidades suficientes
}

// Processa o fechamento da compra: para cada item do carrinho
// - determina quantos serão atendidos (deliverable = min(stock, requested))
// - decrementa o estoque pela quantidade entregue
// - remove do carrinho os itens totalmente atendidos
// - deixa no carrinho apenas o que não foi atendido
// - atualiza car->total para o valor cobrado (somente itens entregues)
void processa_fechamento(Carrinho *car, Filial *filial) {
    if (car == NULL || filial == NULL) return;

    ICarrinho *cur = car->itens;
    ICarrinho *prev = NULL;
    float total_recebido = 0.0f;

    while (cur != NULL) {
        int entregue = 0;

        if (filial->estoque != NULL) {
            IEstoque *e = filial->estoque;
            // percorre circular corretamente
            do {
                if (e->id == cur->id) {
                    // quantidade que a filial pode entregar
                    entregue = (e->qtd < cur->qtd) ? e->qtd : cur->qtd;
                    e->qtd -= entregue; // abate estoque
                    break;
                }
                e = e->prox;
            } while (e != filial->estoque);
        }

        // acumula o valor do que foi realmente entregue
        if (entregue > 0)
            total_recebido += entregue * cur->valor;

        if (entregue == cur->qtd) {
            // item totalmente atendido -> remover do carrinho
            ICarrinho *tofree = cur;
            if (prev == NULL) {
                car->itens = cur->prox;
                cur = car->itens;
            } else {
                prev->prox = cur->prox;
                cur = prev->prox;
            }
            free(tofree);
        } else {
            // parcialmente atendido (entregue < cur->qtd) ou nada atendido
            cur->qtd -= entregue; // reduz a quantidade pedida para a que restou
            prev = cur;
            cur = cur->prox;
        }
    }

    // novo total é o que foi realmente entregue (cobrado)
    car->total = total_recebido;
}

void finaliza(Carrinho *car, DBLojas *db, Catalogo *cat, int id_filial) {
    Filial *filial = db->prim;

    // Faz a busca da filial no banco de dados
    while (filial != NULL && filial->id != id_filial)
        filial = filial->prox;

    // Caso não encontre
    if (filial == NULL)
        printf("\nFilial não encontrada. Venda cancelada.\n");

    int verifica = filial_apta(car, filial); // verifica se a filial é apta

    // Se a filial não for apta
    switch(verifica)
    {
        case -1:
            {
                printf("\nFilial não possui o produto.\n");
                return;
            } break;
        case 0:
            {
                printf("\nFilial possui parcialmente a quantidade de produtos.\n");
            } break;
        case 1:
            {
                printf("\nVenda concluída.\n");
            } break;
    }

    processa_fechamento(car, filial);
    relatorio_pedido(car, id_filial);
}

void relatorio(DBLojas *db)
{

}

// Relatório do pedido finalizado (exibe no terminal)
void relatorio_pedido(Carrinho *car, int id_filial)
{
    printf("\nPedido finalizado na filial %d\n", id_filial);
    ICarrinho *item = car->itens;

    while(item)
    {
        float subtotal = item->qtd * item->valor;
        printf("Produto %d \n Qtd: %d \n Preço: %.2f \n Subtotal: %.2f\n", item->id, item->qtd, item->valor, subtotal);
        item = item->prox;
    }

    printf("\nTOTAL: %.2f\n", car->total);
}

// Relatório de diagnóstico por filial (exibe no terminal)
void relatorio_diagnostico(Carrinho *car, DBLojas *db, Catalogo *cat)
{
    Filial *filial = db->prim;

    while(filial)
    {
        int apta = 1;
        ICarrinho *item = car->itens;

        printf("\nFilial %d\n%s\n", filial->id, filial->nome);

        while(item)
        {
            IEstoque *e = filial->estoque;
            int disponivel = 0;

            while(e)
            {
                if(e->id == item->id)
                {
                    disponivel = e->qtd;
                    break;
                }
                e = e->prox;
            }

            if(disponivel < item->qtd)
            {
                apta = 0;
                printf("Faltando: Produto %d\nQtd faltante: %d\n", item->id, item->qtd - disponivel);
            }

            item = item->prox;
        }

        if(apta)
            printf("Filial apta para atender 100%% do carrinho\n");

        filial = filial->prox;
    }
}
