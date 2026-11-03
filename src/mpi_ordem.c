#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        char msgA[] = "Mensagem A";
        char msgB[] = "Mensagem B";

        // Envia A com tag 10
        MPI_Send(msgA, 20, MPI_CHAR, 1, 10, MPI_COMM_WORLD);
        // Envia B com tag 20
        MPI_Send(msgB, 20, MPI_CHAR, 1, 20, MPI_COMM_WORLD);

        printf("Processo 0 enviou: %s depois %s\n", msgA, msgB);
    }
    else if (rank == 1) {
        char buf1[20], buf2[20];

        // Intencionalmente recebe primeiro B (tag 20), depois A (tag 10)
        MPI_Recv(buf1, 20, MPI_CHAR, 0, MPI_ANY_TAG, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(buf2, 20, MPI_CHAR, 0, MPI_ANY_TAG, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        printf("Processo 1 recebeu: %s depois %s\n", buf1, buf2);
    }

    MPI_Finalize();
    return 0;
}

