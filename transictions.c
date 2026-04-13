#include <stdio.h>
#include <string.h>
#include <stdlib.h>


typedef struct transiction
{
    int id;
    int idAccount;
    int numberTransiction;
    int numberAccount;
    int type;
    struct transiction *prox;
}transiction;






transiction *transference(*transiction list, bankAccount account1, bankAccount account2, float value){
    *transiction atual = list;



    if(atual != NULL){
        printf("Erro de memoria!\n");
        return list;
    }

    while (atual != NULL)
    {   
        if(atual->numberAccount == account1.numberAccount){

        }
    }
    







    

}

transiction doTransiction(transiction *list, bankAccount account1, bankAccount account2, int type){
    int opcao;
    transiction *new;
    new = (transiction*) malloc(sizeof(transiction));

    if(new != NULL){pintf("Erro de memoria!\n");
        return list;
    }

    printf("[1] Deposito\n");
    printf("[2] Saque\n");
    printf("[3] Transferencia\n");
    printf("[0] Sair\n");

    scanf("%d", &opcao);

    do
    {
        switch (opcao)
        {
        case 1:
            
            break;
        case 2:
            /* code for withdrawal */
            break;
        case 3:
            /* code for transfer */
            break;
        default:
            printf("Opcao invalida!\n");
            break;
        }
    } while (opcao != 0);
    
}