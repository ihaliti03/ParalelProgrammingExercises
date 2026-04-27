/*
    Example 3. All processes computes the same expression.

  Date. 21.10.2023
*/ 

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
   int nbproc, myrank;
   int a = 5, result;

   MPI_Init(&argc, &argv);
   MPI_Comm_size(MPI_COMM_WORLD, &nbproc);
   MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

   if (myrank % 2 == 0) result = myrank * a;
   // each process simultaneously computes the expression
   
   //printing the results
   printf("The result from process  %d is %d \n", myrank, result);
   MPI_Finalize();
   return 0;
}


