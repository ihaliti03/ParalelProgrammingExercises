/*
The even process i sends a mesage to the odd process i+1,
The process i + 1 prints the received value.

  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>


using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs, vd, vp;
    MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Status status;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
    vd = myrank;
    if(myrank % 2 == 0) 
	   {
	   	if (myrank < nprocs-1)
       		MPI_Send(&vd, 1, MPI_INT, myrank + 1, 10, comm);
  		 }
	 else
	   MPI_Recv(&vp, 1, MPI_INT, myrank - 1, 10, comm, &status);
	   
	if(myrank % 2 == 1)
	    printf("I am process %d my value is %d and I got the value %d\n", myrank, vd, vp);   
   
    MPI_Finalize();	
    
    return 0;
}
