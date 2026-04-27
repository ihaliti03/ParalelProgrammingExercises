/*
  Product of Matrix and vector.
  Implementation with use of Send/Recv
  
  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs, n = atoi(argv[1]), nlocal;
    double *a, *b, *c, **alocal, *clocal, *alocal_data;
    MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
    nlocal = n / nprocs;
    //memory space allocation for the matrix
    a = new double [n * n];
	//memory space allocation for the vectors
    b = new double [n];
    c = new double [n];
	//memory space allocation for lacal matrix
	alocal_data = new double[nlocal * n];
	alocal = new double*[nlocal];

	for (int i = 0; i < nlocal; i++)
    	alocal[i] = &alocal_data[i * n];

	//memory space allocation for local vector
    clocal = new double [nlocal];
    
    //reading the data
    if(myrank == 0)
    {
    	srand(time(NULL));
		//initialization of the matrix with random numbers between 0 and 1
    	for(int i = 0; i < n; i++)
    	  for(int j = 0; j < n; j++)a[i * n + j] = (double)rand() / RAND_MAX;
    	//initialization of the vector with random numbers between 0 and 1  
    	for(int i = 0; i < n; i++)b[i] = (double)rand() / RAND_MAX;
    	//local part of a to the process zero
    	for(int i = 0; i < nlocal; i++)
    	  for(int j = 0; j < n; j++)alocal[i][j] = a[i * n + j];
    	
    	for(int i = 1; i < nprocs; i++)
    	{
			//send a part of the matrix a to each other process (from zero to each other)
    		MPI_Send(a + i * nlocal * n, n * nlocal, MPI_DOUBLE, i, i, comm);
			//send of the vector b to each other process
    		MPI_Send(b, n, MPI_DOUBLE, i, i + 10, comm);
		}
	}
	else
	{
	  //receive of a part of matrix a, sent by process zero and store it to local matrix alocal	
	  MPI_Recv(&alocal[0][0], n * nlocal,MPI_DOUBLE, 0, myrank, comm, status);
	 
	  //receive of the vector b, sent by process zero
      MPI_Recv(b, n, MPI_DOUBLE, 0, myrank + 10, comm, status);	
	};
	
	//computations, matrix vector product
	for(int i = 0; i < nlocal; i++)
	{
		clocal[i] = 0.0;
		for(int j = 0; j < n; j++)clocal[i] += alocal[i][j] * b[j];
	};
	
	//sending the computed results to process zero
	if(myrank != 0)
	{
		//each process different from process zero send its results to process zero
		MPI_Send(clocal, nlocal, MPI_DOUBLE, 0, myrank, comm);
	}
	else
	{
		//process zero gathers the results
		//results of the process zero
		for(int i = 0; i < nlocal; i++)c[i] = clocal[i];
		//receiving results from each process and store those to vector c
		for(int i = 1; i < nprocs; i++)
		{
			MPI_Recv(c + i * nlocal, nlocal, MPI_DOUBLE, i, i, comm, status);
		}
		//printing the result vector
		cout<<" Result\n";
		for(int i = 0; i < n; i++)printf("%10.5f\t", c[i]);
		cout<<"\n";
	}
    
   MPI_Finalize();	
    
	//deallocation of the allocated memory space
    delete [] a, alocal, b, c, clocal, alocal_data;
    
    return 0;
}