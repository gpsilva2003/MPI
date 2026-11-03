/* 
Redução com Vetor

*/ 
#include <stdio.h> 
#include <math.h>
/* Estaremos utilizando funções e definições MPI. */ 
#include "mpi.h" 

void main(int argc, char** argv) { 
          int i, p, my_rank;            
          float a [4][4] ={1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0,9.0,10.0,11.0,12.0,13.0,14.0,15.0,16.0} ;          /* Valor a ser enviado*/ 
          float b [4][4];          /* Valor a ser recebido */      
          int source;            /* Processo enviando a integral */ 
          int dest = 0;          /* Todas as mensagens vão para  0 */ 
          int tag = 50;
          MPI_Aint extent;
          MPI_Status status;
          MPI_Datatype matrix; 
          
          /* Permite ao sistema iniciar o  MPI */ 
          MPI_Init(&argc, &argv); 
  
          /* Pega o rank do meu processo */ 
          MPI_Comm_rank(MPI_COMM_WORLD, &my_rank); 
  
        /* Encontra quantos processos estão ativos */ 
          MPI_Comm_size(MPI_COMM_WORLD, &p); 

          MPI_Type_extent (MPI_FLOAT, &extent);
  
         /* for  (i = 0; i < 5; i++)  a[i] = (float) (my_rank*5+i);
          MPI_Reduce(&a, &b, 5, MPI_FLOAT, MPI_MAX, dest, MPI_COMM_WORLD);  */
          MPI_Type_struct(count, blockcounts, offsets, oldtypes, &matrix);
          MPI_Bcast(a,b,matrix,1,MPI_COMM_WORLD);
        
        /* Imprime o resultado*/ 
          if (my_rank == dest) { 
                  for (i=0; i<4; i++) printf("Com b[%d] = %f ", i,b[i]); 
                  printf("\n\n"); 
          } 
        /* Derruba o MPI */ 
        MPI_Finalize(); 
} /* main */
