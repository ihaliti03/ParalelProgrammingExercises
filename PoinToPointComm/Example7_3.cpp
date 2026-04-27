/*
  Product of Matrix and vector.
  Implementation with use of Send/Recv
  Version 2. It is used the function malloc instead of square brackets
  
  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) 
{
    
    int myrank, nprocs, n = atoi(argv[1]), nlocal;
    double *a, *b, *c, **alocal, *clocal, *alocal_data;

    MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
    nlocal = n / nprocs;
    
	a = (double*)malloc(n * n* sizeof(double*));
    b = (double*)malloc(n *sizeof(double));
    c = (double*)malloc(n *sizeof(double));

	alocal_data = (double*)malloc(nlocal * n *sizeof(double));
    alocal = (double**)malloc(nlocal * sizeof(double*));
    for(int i = 0; i < nlocal; i++)alocal[i] = &alocal_data[i * n];
    clocal = (double*)malloc(nlocal *sizeof(double));
    
    if(myrank == 0)
    {
    	srand(time(NULL));
    	for(int i = 0; i < n; i++)
    	  for(int j = 0; j < n; j++)a[i * n + j] = (double)rand() / RAND_MAX;
    	  
    	for(int i = 0; i < n; i++)b[i] = (double)rand() / RAND_MAX;
    	
    	for(int i = 0; i < nlocal; i++)
    	  for(int j = 0; j < n; j++)alocal[i][j] = a[i * n + j];
    	
    	for(int i = 1; i < nprocs; i++)
    	{
    		MPI_Send(a + i * nlocal * n, n * nlocal, MPI_DOUBLE, i, i, comm);
    		MPI_Send(b, n, MPI_DOUBLE, i, i + 10, comm);
    		
		}
	}
	else
	{
	  MPI_Recv(&alocal[0][0], n * nlocal, MPI_DOUBLE, 0, myrank, comm, status);
      MPI_Recv(b, n, MPI_DOUBLE, 0, myrank + 10, comm, status);	
	};
	
	
	for(int i = 0; i < nlocal; i++)
	{
		clocal[i] = 0.0;
		for(int j = 0; j < n; j++)clocal[i] += alocal[i][j] * b[j];
	};
	
	if(myrank != 0)
	{
		MPI_Send(clocal, nlocal, MPI_DOUBLE, 0, myrank, comm);
	}
	else
	{
		for(int i = 0; i < nlocal; i++)c[i] = clocal[i];
		for(int i = 1; i < nprocs; i++)
		{
			MPI_Recv(c + i * nlocal, nlocal, MPI_DOUBLE, i, i, comm, status);
		}
		cout<<" Result\n";
		for(int i = 0; i < n; i++)printf("%10.5f\n", c[i]);
		cout<<"\n";
	}
    
   	MPI_Finalize();	
    
    free(a); free(alocal); free(b); free(c); free(clocal), free(alocal_data);
    
    return 0;
}
