/*
  Example 5. Only process 5 will calculate the double of the a.

  Date. 21.10.2023
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
   int nbproc, myrank;
   int a = 15;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &nbproc);
   MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

   // calculation will be done only in process 5
   if( myrank == 5 )a = 2 * a;

   //results
   printf("The result of process %d is %d \n", myrank, a);
   MPI_Finalize();
   return 0;
}

