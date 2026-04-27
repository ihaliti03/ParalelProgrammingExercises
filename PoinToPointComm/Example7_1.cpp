/*
	Product Matrix Vector.
	Implementation with use of Send/Recv
	
  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs;
    int n = atoi(argv[1]), localrow;
	//declaration of the pointers for matrix and vectors
    double *A, *b, *c, *Alocal, *blocal, *clocal;
	
    MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
	   
    localrow = n / nprocs;
    
	//allocation of the memory space 
	//A is a matrix and in the memory is stored as a vector, continuing row by row
    A = (double *)malloc(n * n * sizeof(double));
    b = (double *)malloc(n * sizeof(double));
    c = (double *)malloc(n * sizeof(double));
    //local matrix and vector
    Alocal = (double *)malloc(n * localrow * sizeof(double));
    blocal = (double *)malloc(n * sizeof(double));
    clocal = (double *)malloc(localrow * sizeof(double));
       
    if(myrank == 0)
    {
    	srand(time(NULL));
    	for(int i = 0; i < n; i++)
    	{
    	   blocal[i] = b[i] = (double)rand() / RAND_MAX;
    	   for(int j = 0; j < n; j++) A[i * n + j] = (double)rand() / RAND_MAX;
    	}
    	
    	for(int i = 0; i < localrow; i++)
    	  for(int j = 0; j < n; j++)
    	  {
    	    Alocal[i * n + j] = A[i * n + j];
    	  }
    	   	
    	for(int i = 1; i < nprocs; i++)
    	{
    		//MPI_Send(&A[i * n * localrow], n * localrow, MPI_DOUBLE, i, i, MPI_COMM_WORLD);
    		MPI_Send(A + i * n * localrow, n * localrow, MPI_DOUBLE, i, i, comm);
			MPI_Send(b, n, MPI_DOUBLE, i, i, comm);
    	}	  
    }
    else
    {
		MPI_Recv(Alocal, n * localrow, MPI_DOUBLE, 0, myrank, comm, status);
		MPI_Recv(blocal, n, MPI_DOUBLE, 0, myrank, comm, status);
    }
	
    for(int i = 0; i < localrow; i++)
    {
    	clocal[i] = 0;
    	for(int j = 0; j < n; j++)
    	{
    	  clocal[ i ] += Alocal[i * n + j] * blocal[j];
    	} 
    }
    
    if(myrank != 0)
	      MPI_Send(clocal, localrow, MPI_DOUBLE, 0, myrank, comm);	
    else
    {
	    for(int i = 0; i < localrow; i++)c[i]=clocal[i];
    	for(int i = 1; i < nprocs; i++)
    	  MPI_Recv(c + i * localrow, localrow, MPI_DOUBLE, i, i, comm, status);	
    }
    
    if(myrank == 0)
    {
		printf(" Results\n");   
    	for (int i = 0; i < n; i++)
    	{
    	
    	   	printf(" %10.5f\t", c[i]);
    	   	printf("\n");  
    	}  	
    }
	//deallocation of the memory space    
    free(A); free(b); free(c); free(Alocal); free(blocal);free(clocal);
     
    MPI_Finalize();	
    
    return 0;
}
