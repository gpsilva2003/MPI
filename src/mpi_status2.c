#include <stdio.h>
#include <stdlib.h>
#include "mpi.h"
#define MAX 100

int main(int argc, char *argv[]) { /* mpi_status2.c */
int meu_ranque, total_num, etiq = 0;
int raiz=0, numeros[MAX];
MPI_Status estado;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    if (meu_ranque != raiz) {
    /* Escolhe uma quantidade aleatória de inteiros para enviar para o processo 1 */
        srand(MPI_Wtime());
        total_num = (rand() / (float)RAND_MAX) * MAX;
    /* Envia a quantidade de inteiros para o processo 1 */
        MPI_Send(numeros, total_num, MPI_INT, raiz, etiq, MPI_COMM_WORLD);
        printf("Processo %d enviou %d números para 1\n", meu_ranque, total_num);
    } 
    else 
        if (meu_ranque == raiz) {
    /* Recebe no máximo MAX números do processo 0 */
            MPI_Recv(numeros, MAX, MPI_INT, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &estado);
    /* Quando chega a mensagem, verifica o status para determinar quantos números foram realmente recebidos */
            MPI_Get_count(&estado, MPI_INT, &total_num);
    /* Imprime a quantidade de números e a informação
     adicional que está no manipulador "estado" */
            printf("Processo %d recebeu %d números. Origem da mensagem = %d, etiqueta = %d\n", raiz, total_num, estado.MPI_SOURCE, estado.MPI_TAG);
        }
    MPI_Finalize();           
    return(0);
}
