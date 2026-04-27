/*
   Parallel program that calculates partial sums, so each process must calculate a 
   part of the global sum and print it.
   Sum of the numbers between 1 and given number n.

    Author: J. Ajdari
    Date: 19.03.2026

*/
#include <iostream>
#include <mpi.h>

//prototype of the sum function
int sum(int, int);

int main(int argc, char* argv[])
{
	int nproc, myrank, n = atoi(argv[1]);
	int initial_num, last_num, nlocal, local_sum;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	MPI_Init(&argc, &argv);
	
	MPI_Comm_size(comm, &nproc);
	MPI_Comm_rank(comm, &myrank);
	
	nlocal = n / nproc;//specifies the local number to be calculated for the process
	if(nlocal * nproc < n)nlocal++;//if n is not divisible be nproc, the last process will calculate the remainder numbers
	initial_num = nlocal * myrank + 1;//first number assigned to process
	last_num = nlocal * (myrank + 1);//last number assigned to process
	if (last_num > n)last_num = n;//check if the last number exceeds n
	
	local_sum = sum(initial_num, last_num); //calculates local sum
	
	printf("Process %d has calculated the sum of numbers between %d and %d and the result is %d\n", myrank, initial_num, last_num, local_sum);
		
	MPI_Finalize();
	return 0;
}

//body of the function sum
int sum(int k, int l)
{
	int ls = k;
	while(k < l)ls += ++k;
	return ls;
};