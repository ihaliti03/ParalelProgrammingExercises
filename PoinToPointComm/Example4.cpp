/*
	Maximum component of the vector.
	Number of vector's components is a multiple of the number of processes.

    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) 
{
    
    int myrank, nprocs;
    int n, nloc; //n dimension of the vector, nloc local dimention 
    int max, maxloc, *a, *aloc;
    MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    n = atoi(argv[1]);
        
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
    nloc = n / nprocs;
    
    a = (int *)malloc(n * sizeof(int));
    aloc = (int *)malloc(nloc * sizeof(int));
    
    if(myrank == 0)
    {
    	srand(time(NULL));
    	for(int i = 0; i < n; i++)a[i] = rand() % 1000;
    	for(int i = 0; i < nloc; i++)aloc[i] = a[i];
    	for(int i = 1; i < nprocs; i++)
            MPI_Send(a + i * nloc, nloc, MPI_INT, i, i, comm);	
    }
    else
    MPI_Recv(aloc, nloc, MPI_INT, 0, myrank, comm, status);
    
    maxloc = aloc[0];
    for(int i = 1; i < nloc; i++)
		if(maxloc < aloc[i])maxloc = aloc[i];
    
    if(myrank != 0)
        MPI_Send(&maxloc, 1, MPI_INT, 0, myrank, comm);
    else
    {
    	max = maxloc;
    	for(int i = 1; i < nprocs; i++)
    	{
    		MPI_Recv(&maxloc, 1, MPI_INT, i, i, comm, status);
    		if(maxloc > max)max = maxloc;
    	}
    	printf("The maximum value is %d\n", max);
    }
    
    free(a); free(aloc);
     
    MPI_Finalize();	
    
    return 0;
}
