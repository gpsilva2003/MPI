#include <stdlib.h>
#include <stdio.h>
#include <mpi.h>
#define TAM 1000000

int main(int argc, char* argv[ ]) {
int   num_procs,               /* Número total de processos */
      meu_ranque;                 /* Identificador do processo */
int *vetor1, *vetor2;
int i, soma, total;

double start_time,end_time;
	
	MPI_Init(&argc,&argv);
	MPI_Comm_rank(MPI_COMM_WORLD,&meu_ranque);
	MPI_Comm_size(MPI_COMM_WORLD,&num_procs);

	if (meu_ranque != 0) {
		vetor1 = (int*) malloc(TAM*sizeof(int));
		vetor2 = (int*) malloc(TAM*sizeof(int));
	}
  
    // Parte da tarefa raíz
    if( meu_ranque == 0) {
    // Preenche os vetores com números aleatórios
        srand(MPI_Wtime());

	vetor1 = (int*) malloc(num_procs*TAM*sizeof(int));
	vetor2 = (int*) malloc(num_procs*TAM*sizeof(int));

        for (i = 0;i < num_procs*TAM;i++) {

            vetor1[i] = rand() % 10 ;
            vetor2[i] = rand() % 10;
        }
    }

    // Barreira para sincronizar o início
    MPI_Barrier(MPI_COMM_WORLD);

    // Distribui os dois vetores para o grupo
    MPI_Scatter(vetor1, TAM, MPI_INT, vetor1, TAM, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(vetor2, TAM, MPI_INT, vetor2, TAM, MPI_INT, 0, MPI_COMM_WORLD);

    soma = 0;

    // Cada um multiplica sua parte dos vetores
    for (i = 0;i < TAM; i++) {
        soma += vetor1[i]* vetor2[i];
    }

    // Coleta os resultados das multiplicações parciais, soma tudo e imprime

   MPI_Reduce(&soma, &total, 1, MPI_INT, MPI_SUM,0, MPI_COMM_WORLD); 

    if(meu_ranque == 0)
        printf("Resultado: %d\n", total);

    // Barreira para sincronizar o final
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Finalize();
    return 0;
}

