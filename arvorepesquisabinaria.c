#include <stdio.h>
#include <stdlib.h>

// definindo a estrutura de cada nó
typedef struct no{ //struct no é o apelido interno da estrutura para se autoreferenciar, a estrutura é do tipo struct com nome nó
    int valor; // valor guardado no nó
    struct no *direita, *esquerda; //ponteiro para a direita (para valores maiores) e ponteiro para a esquerda (para valores menores) para structs do tipo no
} NoArv; // apelido externo da estrutura completa (nó da árvore)

NoArv* inserir_versao_1(NoArv *raiz, int num) { //definindo função de inserção com retorno ao end. do nó inserido e parametros end. do nó raiz e valor a ser inserido
     if(raiz == NULL) { //procedimento de inserção (o nó (raiz) está inicialmente vazio), o if verifica se o endereço da raiz está vazio
        NoArv *aux = malloc(sizeof(NoArv)); //novo nó vazio com tamanho de NoArv
        aux -> valor = num; //recebimento do valor pelo nó
        aux -> direita = NULL; //cria o ponteiro para a direita
        aux -> esquerda = NULL; //cria o ponteiro para a esquerda
        return aux; //retorna o endereço do novo nó
     } 
     else { //chamadas recursivas até encontrar nó vazio
        if(num < raiz -> valor) {
            raiz -> esquerda = inserir_versao_1(raiz -> esquerda, num); // novo valor menor que raiz, segue pela esquerda
        } else {
            raiz -> direita = inserir_versao_1(raiz -> direita, num); // novo valor maior que raiz, segue pela direita
        }
     }
     return raiz; // retorna o endereço do nó atual
}

void inserir_versao_2(NoArv **raiz, int num) {
    if(*raiz == NULL) { //verifica se o conteúdo do ponteiro (valores armazenados) é nulo
        *raiz = malloc(sizeof(NoArv));
        (*raiz ) -> valor = num;
        (*raiz) -> esquerda = NULL;
        (*raiz) -> direita = NULL;
    } else {
        if(num < (*raiz) -> valor) inserir_versao_2(&((*raiz) -> esquerda), num);
        else inserir_versao_2(&((*raiz) -> direita), num);
    }
}

void inserir_versao_3(NoArv **raiz, int num) {
    NoArv *aux = *raiz;
    while(aux) {
        if(num < aux -> valor) raiz = &aux -> esquerda;
        else raiz = &aux -> direita;
        aux = *raiz;
    }
    aux = malloc(sizeof(NoArv));
    aux -> valor = num;
    aux -> esquerda = NULL;
    aux -> direita = NULL;
    *raiz = aux;
}

NoArv* buscar_versao_1(NoArv *raiz, int num) {
    if(raiz) {
        if(num == raiz -> valor) return raiz;
        else if(num < raiz -> valor) return buscar_versao_1(raiz -> esquerda, num);
        else return buscar_versao_1(raiz -> direita, num);
    }
    return NULL;
}

NoArv* buscar_versao_2(NoArv *raiz, int num) {
    while(raiz) {
        if(num < raiz -> valor) raiz = raiz -> esquerda;
        else if(num > raiz -> valor) raiz = raiz -> direita;
        else return raiz;
    }
    return NULL;
}

int altura(NoArv *raiz) {
    if(raiz == NULL) return -1;
    else {
        int esq = altura(raiz -> esquerda);
        int dir = altura(raiz -> direita);
        if(esq > dir) return esq + 1;
        else return dir + 1;
    }
}

int quantidade_nos(NoArv *raiz) {
    if(raiz == NULL) return 0;
    else return 1 + quantidade_nos(raiz -> esquerda) + quantidade_nos(raiz -> direita);
}

void imprimir_versao_1(NoArv *raiz) { //impressão não ordenada, começando pelos nós mais a esquerda
    if(raiz) {
        printf("%d", raiz -> valor);
        printf(" ");
        imprimir_versao_1(raiz -> esquerda);
        imprimir_versao_1(raiz -> direita);
    }
}

void imprimir_versao_2(NoArv *raiz) { //impressão ordenada
    if(raiz) {
        imprimir_versao_2(raiz -> esquerda);
        printf("%d", raiz -> valor);
        printf(" ");
        imprimir_versao_2(raiz -> direita);
    }
}

int main() {

    NoArv *raiz = NULL, *busca = NULL; // criação da árvore, inicialmente vazia

    int opcao, valor;

    do {
        printf("\n\t0 - Sair\n\t1 - Insercao\n\t2 - Imprimir\n\t3 - Buscar\n\t4 - Altura\n\t5 - Quantidade de nós\n");
        scanf(" %d", &opcao);

        switch(opcao) {
            case 1:
                printf("\n\tDigite um valor: ");
                scanf("%d", &valor);
                //raiz = inserir_versao_1(raiz, valor);
                //inserir_versao_2(&raiz, valor);
                inserir_versao_3(&raiz, valor);
                break;
            case 2:
                printf("\n\tPrimeira impressao:\n");
                imprimir_versao_1(raiz);
                printf("\n");
                printf("\n\tSegunda impressao:\n");
                imprimir_versao_2(raiz);
                printf("\n");
                break;
            case 3:
                printf("\n\tDigite o valor a ser procurado: ");
                scanf("%d", &valor);
                //busca = buscar_versao_1(raiz, valor);
                busca = buscar_versao_2(raiz, valor);
                if(busca) printf("\n\tValor encontrado: %d\n", busca -> valor);
                else printf("\n\tValor nao encontrado.");
                break;
            case 4:
                printf("\n\tAltura da arvore: %d\n", altura(raiz));
                break;
            case 5:
                printf("\n\tQuantidade de nos: %d\n", quantidade_nos(raiz));
                break;
            default:
                if (opcao != 0) printf("\n\tOpcao invalida");
        }
    } while(opcao != 0);

    return 0;
}