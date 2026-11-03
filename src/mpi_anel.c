#include <stdio.h>
#include <stdlib.h>
#include "mpi.h"

int main(int argc, char *argv[]) {
    int meu_ranque, num_procs, origem, destino, etiq = 0, n;
    // MPI_Status estado;

    if (argc < 2) {
        printf("Valor inválido! Entre com um valor do maior inteiro\n");
        return 0;
    } else {
        n = strtol(argv[1], (char **) NULL, 10);
    }

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if(meu_ranque == 0){
        destino = (meu_ranque+1)%num_procs;
        MPI_Send(&n, 1, MPI_INT, destino, etiq, MPI_COMM_WORLD);
        printf("Processo %d enviou n=%d para %d\n\n", meu_ranque, n, destino);
    }

    while(n != 0){
        destino = (meu_ranque+1)%num_procs;
        origem = (meu_ranque+num_procs-1)%num_procs;
        MPI_Recv(&n, 1, MPI_INT, origem, etiq, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processo %d recebeu n=%d de %d\n", meu_ranque, n, origem);
        if(meu_ranque == 0) n--;
        MPI_Send(&n, 1, MPI_INT, destino, etiq, MPI_COMM_WORLD);
        printf("Processo %d enviou n=%d para %d\n", meu_ranque, n, destino);
    }

        if(meu_ranque == 0){
        MPI_Recv(&n, 1, MPI_INT, num_procs-1, etiq, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processo %d recebeu n=%d de %d\n", meu_ranque, n, num_procs-1);
    }

    printf("--- Processo %d terminou. ---\n", meu_ranque);

    MPI_Finalize();
    return(0);
}
