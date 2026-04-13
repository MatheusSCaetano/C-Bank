#include <stdio.h>
#include <string.h>
#include <stdlib.h>


typedef struct bankAccount
{
    int id;
    int numberAccount;
    char titularName[50];
    char titularCpf[12];
    double balance;
    struct bankAccount *prox;
}bankAccount;


int validateCpf(bankAccount *list, char cpf[12]){

    bankAccount *atual = list;

    while (atual != NULL)
    {
        if(strcmp(atual->titularCpf, cpf) == 0){
            return 1;
        }
        atual = atual->prox;
    }
    return 0; 
}

void saveAccounts(bankAccount *list){
    FILE *arquivo = fopen("contas.txt", "a");

    bankAccount *atual = list;

    if(arquivo != NULL){
        while (atual != NULL)
        {
            fprintf(arquivo, "ID: %d\n", atual->id);
            fprintf(arquivo, "Number Account: %d\n", atual->numberAccount);
            fprintf(arquivo, "Titular Name: %s\n", atual->titularName);
            fprintf(arquivo, "Titular CPF: %s\n", atual->titularCpf);
            fprintf(arquivo, "Balance: %.2f\n", atual->balance);
            fprintf(arquivo, "\n");
            atual = atual->prox;
        }
        fclose(arquivo);
    } else {
        printf("Erro ao abrir o arquivo para salvar as contas.\n");
    }
}


bankAccount *updateAccount(bankAccount *list, bankAccount updatedAccount){
    bankAccount *atual = list;

    while (atual != NULL)
    {
        if(atual->numberAccount == updatedAccount.numberAccount){
            atual->balance = updatedAccount.balance;
            return list;
        }
        atual = atual->prox;
    }
    return list; 
}



bankAccount *createAccount(bankAccount *list){
    bankAccount *newAccount = (bankAccount*)malloc(sizeof(bankAccount));

    char provisoryName[50]; 
    char provisoryCpf[12];
    
    int provisoryId = rand() % 1000;

    printf("Digite o seu nome: ");
    scanf("%s", provisoryName);
    printf("Digite o seu CPF: ");
    scanf("%s", provisoryCpf);

    if(validateCpf(list, provisoryCpf) == 1){
        printf("CPF já cadastrado. Tente novamente.\n");
        free(newAccount);
        return list;
    }

    newAccount->id = provisoryId;
    newAccount->numberAccount = rand() % 10000; 
    strcpy(newAccount->titularName, provisoryName);
    strcpy(newAccount->titularCpf, provisoryCpf);
    newAccount->balance = 0.0;
    newAccount->prox = NULL;

    saveAccounts(newAccount);

    return newAccount;
}



void readAccounts(bankAccount **list){
    FILE *arquivo = fopen("contas.txt", "r");

    if(arquivo == NULL){
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    bankAccount *novo;

    while(1){
        novo = (bankAccount*) malloc(sizeof(bankAccount));

        if(novo == NULL){
            printf("Erro de memoria!\n");
            break;
        }

        int lidos = fscanf(arquivo,
            " ID: %d"
            " Number Account: %d"
            " Titular Name: %49[^\n]"
            " Titular CPF: %14[^\n]"
            " Balance: %f",
            &novo->id,
            &novo->numberAccount,
            novo->titularName,
            novo->titularCpf,
            &novo->balance
        );

        if(lidos != 5){
            free(novo);
            break;
        }

        printf("Conta: %d - %s - %.2f\n", novo->numberAccount, novo->titularName, novo->balance);

        novo->prox = *list;
        *list = novo;
    }
    fclose(arquivo);
}

