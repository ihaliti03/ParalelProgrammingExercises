/*
    Example 6. Calculation of the expression only from the odd processes 
	(the processes with the identification number odd). 

    Date. 21.10.2023
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
   int nbproc, myrank;
   int a = 5;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &nbproc);
   MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

   if( myrank % 2 == 0 )a = myrank * a;
   // % modulo operator - returns the remainder during division, 
   // if the remainder is equal to0 during division by 2, it means that the number is even
   
   //results
   printf("The result of process %d is %d \n", myrank, a);
   MPI_Finalize();
   return 0;
}


