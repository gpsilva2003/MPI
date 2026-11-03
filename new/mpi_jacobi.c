#include <stdio.h>
#include <mpi.h>
#include <math.h>

#define N 100
#define EPSILON 0.1
#define MAX_ITERATIONS 5000

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);

  // Obter o número total de processos e o rank do processo atual
  int num_procs, rank;
  MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  // Criar a matriz de temperaturas e inicializá-la com as condições de fronteira
  double temp[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i == 0 || i == N - 1 || j == 0 || j == N - 1) {
        temp[i][j] = 20.0;
      } else {
        temp[i][j] = 0.0;
      }
    }
  }

  // Definir o ponto central com temperatura 100 graus
  int mid = N / 2;
  temp[mid][mid] = 100.0;

  // Dividir a matriz entre os processos
  int local_N = N / sqrt(num_procs);
  double local_temp[local_N][local_N];
  MPI_Scatter(&temp[0][0], local_N * local_N, MPI_DOUBLE, &local_temp[0][0], local_N * local_N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

  // Variáveis para armazenar a temperatura máxima e mínima da matriz local de cada processo
  double local_max = 0.0;
  double local_min = 100.0;

  // Loop de iteração até atingir a precisão desejada ou o número máximo de iterações
  int iter = 0;
  double max_diff = 100.0;
  while (max_diff > EPSILON && iter < MAX_ITERATIONS) {
    max_diff = 0.0;

    // Atualizar a temperatura de cada ponto da matriz local
    for (int i = 1; i < local_N - 1; i++) {
      for (int j = 1; j < local_N - 1; j++) {
        double new_temp = (local_temp[i - 1][j] + local_temp[



gabriel.silva@gmail.com
Por favor continuar
Claro, aqui está o restante do código que eu havia começado a escrever:

Copy code
#include <stdio.h>
#include <mpi.h>
#include <math.h>

#define N 100
#define EPSILON 0.1
#define MAX_ITERATIONS 5000

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);

  // Obter o número total de processos e o rank do processo atual
  int num_procs, rank;
  MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

 // Criar a matriz de temperaturas e inicializá-la com as condições de fronteira
  double temp[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (i == 0 || i == N - 1 || j == 0 || j == N - 1) {
        temp[i][j] = 20.0;
      } else {
        temp[i][j] = 0.0;
      }
    }
  }

  // Definir o ponto central com temperatura 100 graus
  int mid = N / 2;
  temp[mid][mid] = 100.0;

  // Dividir a matriz entre os processos
  int local_N = N / sqrt(num_procs);
  double local_temp[local_N][local_N];
  MPI_Scatter(&temp[0][0], local_N * local_N, MPI_DOUBLE, &local_temp[0][0], local_N * local_N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

  // Variáveis para armazenar a temperatura máxima e mínima da matriz local de cada processo
  double local_max = 0.0;
  double local_min = 100.0;

  // Loop de iteração até atingir a precisão desejada ou o número máximo de iterações
  int iter = 0;
  double max_diff = 100.0;
  while (max_diff > EPSILON && iter < MAX_ITERATIONS) {
    max_diff = 0.0;

    // Atualizar a temperatura de cada ponto da matriz local
    for (int i = 1; i < local_N - 1; i++) {
      for (int j = 1; j < local_N - 1; j++) {
        double new_temp = (local_temp[i - 1][j] + local_temp[i + 1][j] + local_temp[i][j - 1] + local_temp[i][j + 1]) / 4.0;
        double diff = fabs(new_temp - local_temp[i][j]);
        if (diff > max_diff) {
         

    // Atualizar a temperatura de cada ponto da matriz central
    for (int i = 1; i < local_N - 1; i++) {
      for (int j = 1; j < local_N - 1; j++) {
        double new_temp = (local_temp[i - 1][j] + local_temp[i + 1][j] + local_temp[i][j - 1] + local_temp[i][j + 1]) / 4.0;
        double diff = fabs(new_temp - local_temp[i][j]);
        if (diff > max_diff) {
          max_diff = diff;
        }
        local_temp[i][j] = new_temp;
      }
    }



      // Variáveis para armazenar a temperatura máxima e mínima da matriz local de cada processo
  MinMax local_minmax;
  local_minmax.max = 0.0;
  local_minmax.min = 100.0;

  // Loop de iteração até atingir a precisão desejada ou o número máximo de iterações
  int iter = 0;
  double max_diff = 100.0;
  while (max_diff > EPSILON && iter < MAX_ITERATIONS) {
    max_diff = 0.0;

    // Atualizar a temperatura de cada ponto da matriz local
    for (int i = 1; i < local_N - 1; i++) {
      for (int j = 1; j < local_N - 1; j++) {
        double new_temp = (local_temp[i - 1][j] + local_temp[i + 1][j] + local_temp[i][j - 1] + local_temp[i][j + 1]) / 4.0;
        double diff = fabs(new_temp - local_temp[i][j]);
        if (diff > max_diff) {
          max_diff = diff;
        }
        local_temp[i][j] = new_temp;

        // Atualizar a temperatura máxima e mínima da matriz local
        if (local_temp[i][j] > local_minmax.max) {
          local_minmax.max = local_temp[i][j];
        }
        if (local_temp[i][j] < local_minmax.min) {
          local_minmax.min = local_temp[i][j];
        }
      }
    }

    // Enviar a temperatura máxima e mínima da matriz local para o processo com rank 0
    MPI_Gather(&local_minmax, 1, MPI_DOUBLE_INT, &temp[0][0], 1, MPI_DOUBLE_INT, 0, MPI_COMM_WORLD);

    // Se o processo for o rank 0, determinar a temperatura máxima e mínima da matriz global
    MinMax global_minmax;
    global_minmax.max = 0.0;
    global_minmax.min = 100.0;
    if (rank == 0) {
      for (int i = 0; i < num_procs; i++) {
        if (temp[i][0] > global_minmax.max) {
          global_minmax.max = temp[i][0];
        }
        if (temp[i][1] < global_minmax.min) {
          global_minmax.min = temp[i][1];
        }
      }
    }

    // Enviar a temperatura máxima e mínima da matriz global para todos os processos
    MPI_Bcast(&global_minmax, 1, MPI_DOUBLE_INT, 0, MPI_COMM_WORLD);

    // Atualizar a variável max_diff com a diferença entre a temperatura máxima e mínima da matriz global
    max_diff = global_minmax.max - global_minmax.min;

    iter++;
  }

  // Se o processo for o rank 0, imprimir o resultado final
  if (rank == 0) {
    printf("Iterações: %d\n", iter);
    printf("Temperatura máxima: %f\n", global_minmax.max);
    printf("Temperatura mínima: %f\n", global_minmax.min);
  }

  MPI_Finalize();
  return 0;
}
