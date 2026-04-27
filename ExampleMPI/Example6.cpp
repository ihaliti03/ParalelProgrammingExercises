/*
   Example 8. MPI program where,
   the process zero, calculates and prints the sum of digits of the number n,
   the proces one, prints the number in its reverse order of its digits (e.g. n=321 the result is 123),
   the proces two, prints all divisors of the number n,
   the other processes, they print just a greeting "Hello"
         
    Date. 21.10.2023
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs, n = atoi(argv[1]), s = 0, m = 0;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    
   switch (myrank)
   {
   	case 0:
   		while ( n > 0)
   		{
   			s += n % 10;
			n /= 10;	
		}
		printf(" Process %d, Result %d\n", myrank, s);
		break;
   	case 1:
   		while ( n > 0)
   		{
   			m = 10 * m + n % 10;
			n /= 10;	
		}
		printf(" Process %d, Result %d\n", myrank, m);
		break;
   	case 2:
   		printf(" Process %d, The divisors of n = %d, ", myrank, 1);
   		for(int i = 2; i <= n; i++)
		if( n % i == 0)printf("%d, ", i);
		printf("\n");
		break;
   	default:
   		printf(" Process %d, Hello\n", myrank);
   }
          
    MPI_Finalize();	
    
    return 0;
}
