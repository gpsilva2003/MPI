#include <stdio.h>
#include <string.h>
#include "mpi.h"
 
#define MAX 32
#define LOCAL_MAX 32
#define  MAX_BUF 2000
 
void transpos_anel(float x[], int tam_bloco, float y[], MPI_Comm com_anel);
 
void imprime_vetores(char* titulo, float y[], int tam_bloco, int num_procs);
 
int main(int argc, char** argv) {

int      meu_ranque, num_procs;
float    x[LOCAL_MAX];
float    y[MAX];
int      tam_bloco;
int      i;
 
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
 
    tam_bloco = LOCAL_MAX/num_procs;
    for (i = 0; i < LOCAL_MAX; i++)
        x[i] = (float) meu_ranque;

    if (meu_ranque == 0)
        imprime_vetores("Vetores iniciais processo 0", x, tam_bloco, num_procs);

    transpos_anel(x, tam_bloco, y, MPI_COMM_WORLD);
          
    if (meu_ranque == 0)
        imprime_vetores("Vetores coletados processo 0", y, tam_bloco, num_procs);

    MPI_Finalize();
}   /* Programa Principal */
 
void transpos_anel(
float    x[]        /* entrada  */,
int      tam_bloco  /* entrada  */,
float    y[]        /* saida */,
MPI_Comm  com_anel  /* entrada  */) {
 
int        i, num_procs, meu_ranque;
int        sucessor, predecessor;
int        offset_envia, offset_recebe;
MPI_Status estado;
    

    MPI_Comm_rank(com_anel, &meu_ranque);
    MPI_Comm_size(com_anel, &num_procs);
 
    /* Copia x na posição correta em y */
    for (i = 0; i < tam_bloco; i++)
        y[i + meu_ranque*tam_bloco] = x[i];
 
    sucessor = (meu_ranque + 1) % num_procs;
    predecessor = (meu_ranque - 1 + num_procs) % num_procs;

    MPI_Request pedido[num_procs-1];
    
    for (i = 0; i < num_procs - 1; i++){
        offset_recebe = ((meu_ranque - i - 1 + num_procs) % num_procs)*tam_bloco;
        MPI_Irecv(y + offset_recebe, tam_bloco, MPI_FLOAT,
        predecessor, i, com_anel, &(pedido[i]));    
    }
    
    MPI_Barrier(com_anel);
    
    for (i = 0; i < num_procs - 1; i++) {
        offset_envia = ((meu_ranque - i + num_procs) % num_procs)*tam_bloco;
        MPI_Rsend(y + offset_envia, tam_bloco, MPI_FLOAT,
        sucessor, i, com_anel);
    MPI_Wait(&(pedido[i]), &estado);    
    }
}


void imprime_vetores(
char*    titulo          /* entrada */,
float    y[]            /* entrada */,
int      tam_bloco      /* entrada */,
int      num_procs      /* entrada */) 
{
int  i;
    printf("%s \n", titulo);
    for (i = 0; i < tam_bloco*num_procs; i++) {
    printf( " %3.1f ", y[i]);
    }
    printf ("\n");
   
}  /* Imprime Vetores */
