#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
 
int main(int argc, char** argv){
    int erros = 0, i;
    int meu_ranque, num_procs, origem, destino;
    int cont, *buf;
    
    MPI_Comm com;
    MPI_Status estado;
    MPI_Datatype tipo_novo;
 
    MPI_Init( &argc, &argv );
    com = MPI_COMM_WORLD;
    MPI_Comm_rank( com, &meu_ranque );
    MPI_Comm_size( com, &num_procs );
    
    /* Determina a origem e o destino  */
    origem = 0;
    destino = num_procs - 1;

    MPI_Type_create_resized( MPI_INT, 0, 3 * sizeof(int), &tipo_novo );
    MPI_Type_commit( &tipo_novo );
    for (cont = 1; cont < 65000; cont = cont * 2) {
        buf = (int *)malloc( cont * 3 * sizeof(int) );
        if (!buf) {
            MPI_Abort( com, 1 );
        }
        for (i=0; i<3*cont; i++) buf[i] = -1;
        if (meu_ranque == origem) {
            for (i = 0; i < cont; i++) buf[3*i] = i;
            MPI_Send( buf, cont, tipo_novo, destino, 0, com );
            MPI_Send( buf, cont, tipo_novo, destino, 1, com );
        }
        else if (meu_ranque == destino) {
            MPI_Recv( buf, cont, MPI_INT, origem, 0, com, &estado );
            for (i = 0; i < cont; i++) {
                if (buf[i] != i) {
                    erros++;
                    printf( "buffer[%d] = %d\n", i, buf[i] );
                    fflush(stdout);
                }
            }
            for (i = 0; i < cont*3; i++) buf[i] = -1;
            MPI_Recv( buf, cont, tipo_novo, origem, 1, com, &estado );
            for (i = 0; i < cont; i++) {
                if (buf[3*i] != i) {
                    erros++;
                    printf( "buffer[3*%d] = %d\n", i, buf[i] );
                    fflush(stdout);
                }
            }
        }
    }
      
    MPI_Type_free( &tipo_novo );
 
    MPI_Finalize();
    return erros;
} 

