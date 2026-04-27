/*
   Example 4. All processes works something,
   read the number from the keyboard and if the process is odd then 
   print out the value of the read number, otherwise print out 
   the twice of the read number.
  
   Date. 21.10.2023
*/ 

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
   int nbproc, myrank;
   int a;

   a = atoi(argv[1]);

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &nbproc);
   MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

   if (myrank % 2 == 0)a = 2 * a;
   // the even process calculates the value of double reading
   
   //results
   printf("The result of process %d is %d \n", myrank, a);
   MPI_Finalize();
   return 0;
}


