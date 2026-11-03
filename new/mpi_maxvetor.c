#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);

  // Obter o número total de processos e o rank do processo atual
  int num_procs, rank;
  MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  // Criar o vetor de 1000 elementos e inicializá-lo com valores aleatórios
  int vec[N];
  for (int i = 0; i < N; i++) {
    vec[i] = rand();
  }

  // Dividir o vetor entre os processos
  int local_vec[N / num_procs];
  MPI_Scatter(vec, N / num_procs, MPI_INT, local_vec, N / num_procs, MPI_INT, 0, MPI_COMM_WORLD);

  // Calcular o maior elemento do vetor local de cada processo
  int max = local_vec[0];
  for (int i = 1; i < N / num_procs; i++) {
    if (local_vec[i] > max) {
      max = local_vec[i];
    }
  }

  // Enviar o maior elemento local de cada processo para o processo 0
  int global_max;
  MPI_Reduce(&max, &global_max, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

  // Imprimir o maior elemento global (somente no processo 0)
  if (rank == 0) {
    printf("O maior elemento é: %d\n", global_max);
  }

  MPI_Finalize();
  return 0;
}
