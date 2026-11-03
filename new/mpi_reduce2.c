#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <assert.h>
  
// Cria um vetor de números aleatórios. Cada número tem um valor entre 0 e 1

float *cria_nums_aleat(int num_elementos) {
  float *nums_aleat = (float *)malloc(sizeof(float) * num_elementos);
  assert(nums_aleat != NULL);
  int i;
  for (i = 0; i < num_elementos; i++) {
    nums_aleat[i] = (rand() / (float)RAND_MAX);
  }
  return nums_aleat;
}

int main(int argc, char** argv) {

  if (argc != 2) {
    fprintf(stderr, "Uso: media num_elementos_por_proc\n");
    exit(1);
  }

  int num_elementos_por_proc = atoi(argv[1]);

  MPI_Init(&argc, &argv);

  int meu_ranque;
  MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
  int num_procs;
  MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

  // Cria um vetor de elementos aleatórios em todos os processos
  // Alimenta o gerador de números aleatórios com valores diferentes para cada processo
  srand(MPI_Wtime()*meu_ranque);  
  float *nums_aleat = NULL;
  nums_aleat = cria_nums_aleat(num_elementos_por_proc);

  // Soma os números localmente
  
  float soma_local = 0;
  int i;
  for (i = 0; i < num_elementos_por_proc; i++) {
    soma_local += nums_aleat[i];
  }

  // Imprime os números aleatórios em cada processo
  
  printf("Soma local para o processo %d - %f, avg = %f\n",
         meu_ranque, soma_local, soma_local / num_elementos_por_proc);

  // Reduz todas as somais locais para a soma global 

  float soma_global;
  
  MPI_Reduce(&soma_local, &soma_global, 1, MPI_FLOAT, MPI_SUM, 0,
             MPI_COMM_WORLD);

  /* Imprime o resultado  */
  
  if (meu_ranque == 0) {
    printf("Soma total = %f, media = %f\n", soma_global,
           soma_global / (num_procs * num_elementos_por_proc));
  }

  // Libera 
  free(nums_aleat);
 
  MPI_Barrier(MPI_COMM_WORLD);
  MPI_Finalize();
}
