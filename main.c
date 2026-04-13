#include <stdio.h>
#include <stdlib.h>
#include "bankAccount.c"
#include "string.h"

int main(){
    bankAccount *list = NULL;
    int opcao ;

    do{
        printf("[1] Criar Conta\n");
        printf("[2] Contas Cadastradas\n");
        printf("[3] Sair\n");
        scanf("%d", &opcao);

        switch (opcao){    
            case 1:
                list = createAccount(list);
                break;
            case 2:
                readAccounts(&list);
                break;
            case 3:
                printf("Saindo...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }

    }while(opcao != 3);

    return 0;
}