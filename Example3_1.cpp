/*
   Parallel program that calculates partial sumsof the vector components, 
   so each process must calculate a part of the global sum of vector components 
   and print it.
   A vector with n components of integer numbers between 0 and 100.

    Author: J. Ajdari
    Date: 19.03.2026

*/
#include <iostream>
#include <mpi.h>
#include <ctime>

//prototype of functions
int partsum(int, int, int*);
void readvector(int, int*);
void printvector(int, int*);

int main(int argc, char* argv[])
{
	int nproc, myrank, n, initial_ind, last_ind, nlocal;
	int *a, local_sum;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	n = atoi(argv[1]);
	a = (int*)malloc(n * sizeof(int));

	readvector(n, a);
	
	MPI_Init(&argc, &argv);
	
	MPI_Comm_size(comm, &nproc);
	MPI_Comm_rank(comm, &myrank);
	
	if(myrank == 0){
	#ifdef PRINT
		printvector(n, a);
	#endif
	}

	nlocal = n / nproc;//specifies the local number vector components for the process
	if(nlocal * nproc < n)nlocal++;//if n is not divisible be nproc, the last process will calculate the remainder numbers
	initial_ind = nlocal * myrank;//first index
	last_ind = nlocal * (myrank + 1) - 1;//last index
	if (last_ind >= n)last_ind = n - 1;//check if the last index exceeds n

	local_sum = partsum(initial_ind, last_ind, a); //calculates local sum
	
	printf("Process %d, indexes %d and %d, result %d\n", myrank, initial_ind, last_ind,local_sum);
	
	MPI_Finalize();
    free(a);
	return 0;
}

//body of the function partsum
int partsum(int k, int l, int *b)
{
	int ls = b[k];
	while(k < l)ls += b[++k];
	return ls;
};

//body of the function readvector
void readvector(int m, int *b)
{
	srand(time(NULL));
	for(int i = 0; i < m; i++)b[i] = rand() % 100;
};

//body of the function printvector
void printvector(int m, int *b)
{
	printf("Vector \n");
	for(int i = 0; i < m; i++)printf("%d\t",b[i]);
	printf("\n");
};