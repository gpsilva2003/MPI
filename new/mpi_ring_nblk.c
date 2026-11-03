   /* nonblock.c -- aOperação de allgather em anel utilizando 
    * sends e receives não-bloqueantes. 
    * Entrada: serie de blocksizes para allgather,  para parar.
    * Saída: Conteúdo do vetor recolhido em cada processo -- lista dos
    *     ranks dos processos, cada rank aparecendo em um bloco 
    *     de tamanho blocksize.
    * Nota:  os tamanhos dos vetores são fixos em MAX e LOCAL_MAX.
    *
    * Veja Cap , pp. 298 & ff, Pacheco.
   */
  
  #include <stdio.h>
  #include <string.h>
  #include "mpi.h"
  #include "cio.h"
  
  #define MAX 28
  #define LOCAL_MAX 28
  
  void Allgather_ring(float x[], int blocksize,
           float y[], MPI_Comm ring_comm);
  
  void Print_arrays(MPI_Comm io_comm, char* title, 
           float y[], int blocksize);
  
  
  /********************************************************************/
  main(int argc, char* argv[]) {
      int       p;
      int       my_rank;
      float     x[LOCAL_MAX];
      float     y[MAX];
      int       blocksize;
      MPI_Comm  io_comm;
      int       i;
  
      MPI_Init(&argc, &argv);
      MPI_Comm_size(MPI_COMM_WORLD, &p);
      MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
      MPI_Comm_dup(MPI_COMM_WORLD, &io_comm);
      Cache_io_rank(MPI_COMM_WORLD, io_comm);
  
      Cscanf(io_comm,"Entre o tamanho do vetor local ","%d", &blocksize);
  
      while(blocksize > ) {
          for (i = ; i < blocksize; i++)
              x[i] = (float) my_rank;
          Allgather_ring(x, blocksize, y, MPI_COMM_WORLD);
          Print_arrays(io_comm, "Gathered_arrays", y, blocksize);
          /* Enter  to stop. */
          Cscanf(io_comm,"Entre o tamanho do vetor local",
              "%d", &blocksize);
      }
  
      MPI_Finalize();
  }  /* main */
  
  
  /********************************************************************/
  void Allgather_ring(
           float     x[]        /* in  */, 
           int       blocksize  /* in  */, 
           float     y[]        /* out */, 
           MPI_Comm  ring_comm  /* in  */) {
  
      int         i, p, my_rank;
      int         successor, predecessor;
      int         send_offset, recv_offset;
      MPI_Status  status;
      MPI_Request send_request;
      MPI_Request recv_request;
  
      
      MPI_Comm_size(ring_comm, &p);
      MPI_Comm_rank(ring_comm, &my_rank);
  
      /* Copia x na posição correta em y */
      for (i = ; i < blocksize; i++)
          y[i + my_rank*blocksize] = x[i];
  
      successor = (my_rank + ) % p;
      predecessor = (my_rank -  + p) % p;
  
      send_offset = my_rank*blocksize;
      recv_offset = ((my_rank -  + p) % p)*blocksize;
      for (i = ; i < p - 1; i++) {
          MPI_Isend(y + send_offset, blocksize, MPI_FLOAT,
              successor, , ring_comm, &send_request);
          MPI_Irecv(y + recv_offset, blocksize, MPI_FLOAT,
              predecessor, , ring_comm, &recv_request );
  
          send_offset = ((my_rank - i -  + p) % p)*blocksize;
          recv_offset = ((my_rank - i -  + p) % p)*blocksize;
  
          MPI_Wait(&send_request, &status);
          MPI_Wait(&recv_request, &status);
      }
  } /* Allgather_ring */
  
 
 /********************************************************************/
 void Print_arrays(
          MPI_Comm  io_comm    /* in */,
          char*     title      /* in */, 
          float     y[]        /* in */, 
          int       blocksize  /* in */) {
 
     char item[16];
     char list[4*MAX];
     int  i;
     int  p;
 
     MPI_Comm_size(io_comm, &p);
 
     list[0] = '\0';
     for (i = 0; i < blocksize*p; i++) {
         sprintf(item, "%3.1f ", y[i]);
         strcat(list, item);
     }
     Cprintf(io_comm, title, "%s", list);
 }  /* Print_arrays */

