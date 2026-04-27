/*
   Exampl 7. MPI where the even processes compute the sum of the even numbers from zero until the 
   its number-name, while the odd processes compute the factoriel of the its number-name.
   
   The processes print the results in the format the rank of the process, computed result.
   
    Date. 21.10.2023
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    
    if(myrank % 2 == 0)
    {
    	int s = 0;
    	for( int i = 2; i <= myrank; i = i + 2)s += i;
    	printf(" Process %d, Result %d\n", myrank, s);
	}
	else
	{
		int f = 1;
		for(int i = 1; i <= myrank; i++)f *= i;
		printf(" Process %d, Result %d\n", myrank, f);
	};
       
    MPI_Finalize();	
    
    return 0;
}
