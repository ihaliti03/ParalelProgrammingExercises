/*
  Example 2. Parallel program written in C++.
  The program activates some parallel processes and each process as an output writes the sentence  
  "Greetings from process x of  xx, processor name ssss!".

  Date. 21.10.2023
*/

#include <mpi.h>
#include <iostream>

using namespace std;

int main( int argc, char *argv[] )
{
    int numprocs, myrank, namelen, i;
    char processor_name[MPI_MAX_PROCESSOR_NAME];
    //array (field) which will be used to store the name of the process/processor

    MPI_Init(&argc, &argv );
    MPI_Comm_size(MPI_COMM_WORLD, &numprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    MPI_Get_processor_name( processor_name, &namelen);
    //returns name and name's length of the processor

	printf(" Hello from process %d The name of processor / computer is %s \n", myrank, processor_name);

    MPI_Finalize();

    return 0;
}

