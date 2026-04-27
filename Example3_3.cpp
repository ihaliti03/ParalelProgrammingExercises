/*
   Parallel program that calculates partial sumsof the vector components, 
   so each process must calculate a part of the global sum of vector components 
   and print it.
   A vector with n components of real numbers between 0 and 1.
   Time mauserement is added to the program.

    Author: J. Ajdari
    Date: 19.03.2026

*/
#include <iostream>
#include <mpi.h>
#include <ctime>

//prototype of functions
double partsum(long, long, double*);
void readvector(long, double*);
void printvector(long, double*);

int main(int argc, char* argv[])
{
	int nproc, myrank;
    long n, initial_ind, last_ind, nlocal;
	double *a, local_sum;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	n = atol(argv[1]);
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

    double time_spend = MPI_Wtime(); // Start the timer
    
	nlocal = n / nproc;//specifies the local number vector components for the process
	if(nlocal * nproc < n)nlocal++;//if n is not divisible be nproc, the last process will calculate the remainder numbers
	initial_ind = nlocal * myrank;//first index
	last_ind = nlocal * (myrank + 1) - 1;//last index
	if (last_ind >= n)last_ind = n - 1;//check if the last index exceeds n

	local_sum = partsum(initial_ind, last_ind, a); //calculates local sum
	
    time_spend = MPI_Wtime() - time_spend; // Stop the timer and calculate elapsed time

	printf("Process %d, result %15.8f, elapsed time %20.15f sec.\n", myrank, local_sum, time_spend);
	
	MPI_Finalize();
    free(a);
	return 0;
}

//body of the function partsum
double partsum(long k, long l, double *b)
{
	double ls = b[k];
	while(k < l)ls += b[++k];
	return ls;
};

//body of the function readvector
void readvector(long m, double *b)
{
	srand(time(NULL));
	for(long i = 0; i < m; i++)b[i] = (double)rand() / RAND_MAX;
};

//body of the function printvector
void printvector(long m, double *b)
{
	printf("Vector \n");
	for(long i = 0; i < m; i++)printf("%10.7f\t",b[i]);
	printf("\n");
};