#include <stdio.h>
#include "mpi.h"

int main(int argc, char *argv[]) { /* mpi_bcast.c  */
int valor[5], meu_ranque, temp, raiz = 0;
MPI_Comm comm=MPI_COMM_WORLD;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(comm, &meu_ranque);
    /* Cada processo tem um valor inicial diferente */
    printf("O processo com ranque %d tem inicialmente o valor: ", meu_ranque);
    for (int i=0;  i < 5 ; i++){
	valor[i] = meu_ranque;
    	printf(" %d", valor[i]);
    }
    	printf(" \n");
    /* O valor a ser enviado é lido pelo processo raiz */
    if (meu_ranque == raiz) {
        printf("Entre um valor: \n");
        scanf("%d", &temp);    
    }
    for (int i=0;  i < 5 ; i++){
	valor[i] = temp;
    }
    /* A rotina de difusão é chamada por todos processos, apenas o processo raiz envia, os demais recebem */
    MPI_Bcast(&valor, 5, MPI_INT, raiz, comm);
    /* O valor agora é o mesmo em todos os processos */
    printf("O processo com ranque %d recebeu o valor: ", meu_ranque);
    for (int i=0;  i < 5 ; i++){
    	printf(" %d", valor[i]);
    }
    	printf(" \n");
    /* Termina a execução */
    MPI_Finalize();
    return 0;
}
