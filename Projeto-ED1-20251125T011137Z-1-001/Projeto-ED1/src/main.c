#include<stdio.h>
#include<stdlib.h>
#include "../include/func.h"

int main()
{
    // Variáveis iniciais
    int opt = 0;
    Catalogo *catalogo = (Catalogo*) malloc(sizeof(Catalogo)); // Catálogo onde ficará as especificações dos produtos da rede
    catalogo->p_item = NULL;
    catalogo->u_item = NULL;
    
    DBLojas *db = db_aloc();
    Carrinho *car = c_aloc();

    FILE *log;

    // Fluxo do programa
    while(opt >= 0)
    {
        printf("\nBem-vindo ao sistema de estoque! A seguir as opções:\n");
        printf("\n[1] Carregar dados\n[2] Pesquisa\n[3] Carrinho\n[4] Verificar disponibilidade\n[5] Finalizar compra\n[6] Relatórios\n[0] Sair");
        printf("\nDigite aqui: ");
        scanf("%d", &opt);

        switch(opt)
        {
            case 0:
                {
                    opt = -1;
                } break;
            case 1:
                {
                    carrega(catalogo, db);
                } break;
            case 2:
                {
                    pesquisa(catalogo->p_item);
                } break;
            case 3:
                {
                    carrinho(car, catalogo, log);
                } break;
            case 4:
                {
                    verifica_dis(car, db, catalogo);
                } break;
            case 5:
                {
                    int id_filial;
                    printf("\nDigite o ID da filial para finalizar a compra: ");
                    scanf("%d", &id_filial);

                    finaliza(car, db, catalogo, id_filial);
                } break;
            case 6:
                {
                    relatorio(db);
                } break;
            default:
                {
                    printf("\nComando não encontrado, tente novamente.\n");
                } break;
        }
    }

    printf("\nPrograma finalizado.\n");

    Item *c_aux = catalogo->p_item;
    while(c_aux != NULL)
    {
        Item *temp = c_aux->prox;
        free(c_aux);
        c_aux = temp;
    }

    free(catalogo);

    Filial *f_aux = db->prim;
    while(f_aux != NULL)
    {
        Filial *temp = f_aux->prox;

        IEstoque *ie_aux = f_aux->estoque;
        do {
            IEstoque *ie_temp = ie_aux->prox;
            free(ie_aux);
            ie_aux = ie_temp;
        } while(ie_aux != f_aux->estoque);

        free(f_aux);
        f_aux = temp;
    }

    free(db);

    ICarrinho *car_aux = car->itens;
    while(car_aux != NULL)
    {
        ICarrinho *temp = car_aux->prox;
        free(car_aux);
        car_aux = temp;
    }

    free(car);

    return 0;
}
