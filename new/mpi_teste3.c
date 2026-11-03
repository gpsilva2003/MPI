#include <stdlib.h>
#include "mpi.h"
#define TAM_TOTAL 1024*1024

int main (int argc, char *argv[]) {

int i, meu_ranque, num_procs;
/* Ranque e número de processos */
int num_ints, tam_vet, *vet_escrita;
MPI_Aint lim_inf, extensao;
MPI_Datatype etype, filetype, contiguo;
MPI_Offset disp;
MPI_File arquivo;

	MPI_Init(&argc, &argv);
	MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
	MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
/* Cria o tipo inicial com 2 inteiros */
	MPI_Type_contiguous(2, MPI_INT, &contiguo);
/* Estende o tipo para 6 inteiros, criando 4 buracos */
	lim_inf = 0;
	extensao = num_procs * 2 * sizeof(int);
	MPI_Type_create_resized(contiguo, lim_inf, extensao, &filetype);
	MPI_Type_commit(&filetype);
/* Calcula o tamanho do vetor em cada processo */
	tam_vet = TAM_TOTAL/num_procs;
	vet_escrita = (int*) malloc(tam_vet);
	num_ints = tam_vet/sizeof(int);
/* O conteúdo do vetor depende do ranque do processo */
	for (i = 0; i < num_ints; i++) /* REVER */
		vet_escrita[i] = meu_ranque;
/* Calcula o deslocamento inicial em bytes */
	disp = 2 * sizeof(int) * meu_ranque;
	etype = MPI_INT;
/* Todos os processos abrem o arquivo para leitura e escrita */
	MPI_File_open(MPI_COMM_WORLD, "arquivo2.dat", MPI_MODE_CREATE | MPI_MODE_RDWR, MPI_INFO_NULL, &arquivo);
/* Cria a mesma vista de arquivo para todos os processos */
	MPI_File_set_view(arquivo, disp, etype, filetype,"native", MPI_INFO_NULL);
/* Escrita coletiva onde cada processo escreve num_ints, pulando os buracos
automaticamente */
	MPI_File_write(arquivo, vet_escrita, num_ints, MPI_INT,
MPI_STATUS_IGNORE);
/* Todos os processos fecham o arquivo */
	MPI_File_close(&arquivo);
/* Termina a execução */
	MPI_Finalize();
	return 0;
}
