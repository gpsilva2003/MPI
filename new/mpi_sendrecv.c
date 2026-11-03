/* 
* Exemplo MPI_Sendrecv
* Neste exemplo os processos 0 e 1 trocam o valor de um inteiro 
* Deve ser executado com apenas 2 processos
*
* Compile com mpicc mpi_sendrecv.c -o sendrecv
* Execute com  mpirun -n 2 ./sendrecv
*/

#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    int meu_ranque,num_procs;
    int dados, dados_locais;
    int destino;
    MPI_Status estado;
    const int raiz=0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if (num_procs != 2) { 
        if (meu_ranque == raiz)
        printf("Por favor execute com apenas 2 processos  \n");
        MPI_Finalize();
        exit(0);
    }

    dados = meu_ranque*2+1; // Dado a ser enviado

    printf("[Processo %d]: tem dado %d \n",meu_ranque,dados);

    destino = (meu_ranque == raiz)? 1 : 0; //determina o destino

    MPI_Sendrecv( &dados, 1, MPI_INT, destino, 0, &dados_locais, 1, MPI_INT, destino, 0, MPI_COMM_WORLD, &estado );

    printf("[Processo %d]:  recebeu o  dado: %d\n", meu_ranque, dados_locais);

    MPI_Finalize();
    return 0;
}

