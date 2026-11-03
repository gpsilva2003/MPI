/*
 * Paralelização
 * Calpi
 * calpi.c
 * Ultima revisão GPS 23/11/2015 
 */

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "mpi.h"

#define f(x) ((double)(4.0/(1.0+x*x)))
#define pi ((double)(4.0*atan(1.0)))

long int solicita (void);
void coleta (double soma, double tempo);

int main (int argc, char *argv[])
     
{
  /* Este programa bem simples aproxima pi calculando pi = integral 
   * de 0 até 1 de 4/(1+x*x)dx que é aproximando pela soma de 
   * k=1 até N de 4 / ((1+[(1/N)*(k-1/2)]**2) e então
   * multiplicando a soma por (1/N). (Esta regra de integração numérica
   * é chamada de "Midpoint rule" e pode ser encontrada em vários livros
   * de análise numérica). O único dado de entrada necessário é N.                                  
   */
  double sum_parc,sum, w;
  long int i, N;
  int meu_ranque, num_procs;
  double inicio, fim;

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
  MPI_Comm_size(MPI_COMM_WORLD, &num_procs); 
  /* 
   * A rotina solicita irá pegar e propagar o valor de N
   */
  if (meu_ranque == 0 ) N = solicita();

  MPI_Bcast(&N, 1,  MPI_LONG, 0, MPI_COMM_WORLD);

  while (N > 0) {
    w = 1.0/(double)N;
    sum = 0.0;
    sum_parc = 0.0;
    inicio = MPI_Wtime();
    for (i = meu_ranque + 1; i <= N; i += num_procs)
      sum_parc = sum_parc + f(((double)i-0.5)*w);
    sum_parc = sum_parc * w;

    MPI_Reduce(&sum_parc, &sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    /*
     * A rotina coleta irá coletar e imprimir resultados 
     */
    fim = MPI_Wtime();
    if(meu_ranque == 0 ) {
	coleta (sum, fim-inicio); 
        N  = solicita ();
     }
    MPI_Bcast(&N, 1,  MPI_LONG, 0, MPI_COMM_WORLD);
  }

  MPI_Finalize();
  return (0);
}


/*  --------------------------------------------------------------  */
long int solicita (void)
{
  long int N;
  printf ("Entre o número de intervalos para a  aproximação:(0 para terminar)\n");
  scanf("%ld",&N);
  return (N);
}

/*  --------------------------------------------------------------  */
void coleta(double sum, double tempo)
{
  double err;
  err = sum - pi;
  printf("soma = %7.5f, erro = %10e\n tempo =%2.2f \n", sum, err, tempo);
}

