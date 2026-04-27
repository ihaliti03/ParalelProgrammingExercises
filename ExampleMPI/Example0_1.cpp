/*
  Example 1. Parallel program written in C++.
  The program activates some parallel processes and each process as an output writes the sentence  
  "Greetings from process x of  xx!".

  Date. 21.10.2023
*/

#include <iostream> // includes/calls input/output stream library
#include <mpi.h>
// includes/calls MPI environment (it is a library for parallel processing)

int main(int argc, char *argv[])
{
  int nbproc, myrank; 
// local variables, nbproc stores the number of processes, 
//myrank stores the identification name (number) of the process
	
  MPI_Init(&argc, &argv);
//initialization of the parallel environment, this is the first line from the parallel part
//it must be before the call of any other command or function from parallel environment
  MPI_Comm_size(MPI_COMM_WORLD, &nbproc);
//returns the number of processes into communicator and stores this to variable nbproc
  MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
//each process gets unique name which is a number between 0 and nbproc, is stored to myrank
	  
  printf("Hello from process %d \n", myrank);

  MPI_Finalize();
  //closes the parallel environment, must be the last line of the parallel part
 
  return 0;
}

