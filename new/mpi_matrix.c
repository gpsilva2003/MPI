#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv){
int n=10, m=20, p, rank;
float *A, *B, *C;
int *sendcounts, *displs;

        MPI_Init(&argc,&argv);
	MPI_Comm_size(MPI_COMM_WORLD, &p);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	A = (float*) malloc(n * m * sizeof(float));
	B = (float*) malloc(m * p * sizeof(float));
	C = (float*) malloc(n * p * sizeof(float));

  // Inicialize as matrizes A e B com os valores desejados
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      A[i*m+j] = i + j;
    }
  }
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < p; j++) {
      B[i*p+j] = i * j;
    }
  }

	sendcounts = (int*) malloc(p * sizeof(int));
	displs = (int*) malloc(p * sizeof(int));

// Distribuição equilibrada das linhas de A para cada processo
	for (int i = 0; i < p; i++) {
  		sendcounts[i] = n / p;
  		displs[i] = i * sendcounts[i];
	}

// Distribuição das linhas de A para cada processo
	float *subA;
	subA = (float*) malloc(sendcounts[rank] * m * sizeof(float));
	MPI_Scatterv(A, sendcounts, displs, MPI_FLOAT, subA, sendcounts[rank] * m, MPI_FLOAT, 0, MPI_COMM_WORLD);
	float *localC;
	localC = (float*) malloc(sendcounts[rank] * p * sizeof(float));

	for (int i = 0; i < sendcounts[rank]; i++) {
  		for (int j = 0; j < p; j++) {
    			localC[i*p+j] = 0.0;
    			for (int k = 0; k < m; k++) {
      				localC[i*p+j] += subA[i*m+k] * B[k*p+j];
    			}
  		}
	}
//	if (rank == 0) {
  		MPI_Gatherv(localC, sendcounts[rank] * p, MPI_FLOAT, C, sendcounts, displs, MPI_FLOAT, 0, MPI_COMM_WORLD);
//	} else {
//  		MPI_Gatherv(localC, sendcounts[rank] * p, MPI_FLOAT, NULL, NULL, NULL, MPI_FLOAT, 0, MPI_COMM_WORLD);
//	}
	if (rank == 0) {
  		for (int i = 0; i < n; i++) {
    			for (int j = 0; j < p; j++) {
      				printf("%f ", C[i*p+j]);
    			}
    		printf("\n");
  		}
	}
	MPI_Finalize();
free(A);
free(B);
free(C);
free(sendcounts);
free(displs);
free(subA);
free(localC);
}
