/*
    Example of sending integer value from a process to another process.
    The example should be executed only with two processes.
 
    Date. 30.03.2025
    Author. J. Ajdari
*/


#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char **argv) {
    
    int rank, numtasks;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &numtasks);
    MPI_Comm_rank(comm, &rank);
    int a, b;
    MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Status stat;
    
    if(rank == 0)
    {
    	a=10;b=10;
    	MPI_Send(&a, 1, MPI_INT, 1, 10, comm);
        MPI_Recv(&b, 1, MPI_INT, 1, 100, comm, &stat);
        printf(" The value of a on process 0 is %d\n", a);
    	printf(" The value of b on process 0 is %d\n", b);
    }
    else
    {
    	a=20;b=20;
    	MPI_Send(&b, 1, MPI_INT, 0, 100, comm);
    	MPI_Recv(&a, 1, MPI_INT, 0, 10, comm, &stat);
        printf(" The value of a on process 1 is %d\n", a);
    	printf(" The value of b on process 1 is %d\n", b);
    }
         
    MPI_Finalize();	
    
    return 0;
}
