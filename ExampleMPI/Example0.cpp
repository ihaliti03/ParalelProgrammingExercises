/*
  Example 1. Parallel program written in C++.
  The program activates some parallel processes and each process as an output writes the sentence  
  "Greetings from process x of  xx!".

  Date. 21.10.2023
*/

#include <iostream> 
#include <mpi.h>

int main(int argc, char *argv[])
{
  int numproc, myrank; 
	
  MPI_Init(&argc, &argv);

  MPI_Comm_size(MPI_COMM_WORLD, &numproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

  printf("Greetings from process %d of %d!\n", myrank, numproc);

  MPI_Finalize();
  return 0;
}

