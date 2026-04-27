/*
   Parallel program that calculates partial sumsof the vector components, 
   so each process must calculate a part of the global sum of vector components 
   and print it.
   A vector with n components of real numbers between 0 and 1.

    Author: J. Ajdari
    Date: 19.03.2026

*/
#include <iostream>
#include <mpi.h>
#include <ctime>

//prototype of functions
double partsum(int, int, double*);
void readvector(int, double*);
void printvector(int, double*);

int main(int argc, char* argv[])
{
	int nproc, myrank, n, initial_ind, last_ind, nlocal;
	double *a, local_sum;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	n = atoi(argv[1]);
	a = (double*)malloc(n * sizeof(double));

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
	
	printf("Process %d, result %20.7f\n", myrank, local_sum);
	
	MPI_Finalize();
    free(a);
	return 0;
}

//body of the function partsum
double partsum(int k, int l, double *b)
{
	double ls = b[k];
	while(k < l)ls += b[++k];
	return ls;
};

//body of the function readvector
void readvector(int m, double *b)
{
	srand(time(NULL));
	for(int i = 0; i < m; i++)b[i] = (double)rand() / RAND_MAX;
};

//body of the function printvector
void printvector(int m, double *b)
{
	printf("Vector \n");
	for(int i = 0; i < m; i++)printf("%10.7f\t",b[i]);
	printf("\n");
};