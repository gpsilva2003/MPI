#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 5000  // tamanho da matriz

int main(int argc, char *argv[]) {
    int rank, size;
    int i, j;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Cada processo manipula um bloco de linhas
    int linhas_por_proc = N / size;

    // Verifica se N é divisível pelo número de processos
    if (N % size != 0) {
        if (rank == 0)
            printf("Erro: N (%d) deve ser divisível pelo número de processos (%d)\n", N, size);
        MPI_Finalize();
        return 1;
    }

    // Alocação das matrizes locais
    int (*A_local)[N] = malloc(linhas_por_proc * N * sizeof(int));
    int (*B_local)[N] = malloc(linhas_por_proc * N * sizeof(int));
    int (*C_local)[N] = malloc(linhas_por_proc * N * sizeof(int));

    // Matrizes completas só no processo 0
    int (*A)[N] = NULL;
    int (*B)[N] = NULL;
    int (*C)[N] = NULL;

    if (rank == 0) {
        A = malloc(N * N * sizeof(int));
        B = malloc(N * N * sizeof(int));
        C = malloc(N * N * sizeof(int));

        // Inicializa as matrizes A e B
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) {
                A[i][j] = i + j;
                B[i][j] = i - j;
            }

        start_time = MPI_Wtime(); // Início da contagem de tempo
    }

    // Distribui partes de A e B entre os processos
    MPI_Scatter(A, linhas_por_proc * N, MPI_INT, A_local, linhas_por_proc * N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(B, linhas_por_proc * N, MPI_INT, B_local, linhas_por_proc * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Cada processo realiza a soma das suas linhas
    for (i = 0; i < linhas_por_proc; i++)
        for (j = 0; j < N; j++)
            C_local[i][j] = A_local[i][j] + B_local[i][j];

    // Coleta os resultados no processo 0
    MPI_Gather(C_local, linhas_por_proc * N, MPI_INT, C, linhas_por_proc * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Exibe o resultado final
    if (rank == 0) {
        end_time = MPI_Wtime();
        printf("C[0][0] = %d, C[N-1][N-1] = %d\n", C[0][0], C[N-1][N-1]);
        printf("Tempo total de execução: %f segundos\n", end_time - start_time);
        free(A);
        free(B);
        free(C);
    }

    free(A_local);
    free(B_local);
    free(C_local);

    MPI_Finalize();
    return 0;
}

