#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
int ranque, num_procs;
int versao, subversao;
int ret, iniciado, finalizado;

    MPI_Initialized(&iniciado);
    if (!iniciado) {
        ret = MPI_Init(&argc, &argv);
        if (ret != MPI_SUCCESS) {
             printf("Erro ao iniciar o programa MPI. Abortando.\n");
            MPI_Abort(MPI_COMM_WORLD, ret);
        }
   }
   MPI_Comm_rank(MPI_COMM_WORLD, &ranque); 
   MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
   MPI_Get_version(&versao, &subversao);
   printf("%d, %d, %d, %d \n", ranque, num_procs, versao, subversao);
  MPI_Finalized(&finalizado);
  if (!finalizado) 
      MPI_Finalize();
  return 0;
}
