/*
  Product of Matrix and vector.
  Implementation with use of Send/Recv
  
  For reading data and computation are used a function.
  
  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

void ReadMatrix(int, int, int, double**, MPI_Comm, MPI_Status*);
void ReadVector(int, int, int, double*, MPI_Comm, MPI_Status*);
void PrintVector(int, int, double*);
void Multiply(int, int, double **, double *, double *);

int main(int argc, char **argv) {
    
    int myrank, nprocs;
    int	n = atoi(argv[1]), nlocal;
    double *b, *c, **alocal, *clocal, *alocal_data;
	
	MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
	//number of local elements 
    nlocal = n / nprocs;
      
	//memory space allocation for the vectors
    b = (double*)malloc(n * sizeof(double));
    c = (double*)malloc(n * sizeof(double));
	//memory space allocation for lacal matrix
	alocal_data = (double*)malloc(nlocal * n * sizeof(double));
    alocal = (double**)malloc(nlocal * sizeof(double*));
    for(int i = 0; i < nlocal; i++)alocal[i] = alocal_data + i * n;
	
	//memory space allocation for local vector
    clocal = (double*)malloc(nlocal * sizeof(double));
	
    //read and distrubute the matrix a	
    ReadMatrix(0, nprocs, n, alocal, comm, status);
	//read and distrubute the vector b
    ReadVector(0, nprocs, n, b, comm, status); 
 
	//computations, matrix vector product
	Multiply(n, nlocal, alocal, b, clocal);
		
	//sending the computed results to process zero
	if(myrank != 0)//each process different from process zero send its results to process zero
		MPI_Send(clocal, nlocal, MPI_DOUBLE, 0, myrank, comm);
	else //process zero gathers the results
	{   
		//results of the process zero
		for(int i = 0; i < nlocal; i++)c[i] = clocal[i];
		//receiving results from each process and store those to vector c
		for(int i = 1; i < nprocs; i++)
			MPI_Recv(c + i * nlocal, nlocal, MPI_DOUBLE, i, i, comm, status);

		//process zero prints the result
		#ifdef PRINT
			PrintVector(myrank, n, c);
		#endif
	}
   	
   	MPI_Finalize();	
    
   free(alocal); free(b); free(c); free(clocal); free(alocal_data);
    
    return 0;
}


void ReadMatrix(int mrank, int nrproc, int n, double**al, MPI_Comm com, MPI_Status *stat)
{
	int nl = n / nrproc;
		
	//reading the data
    if(mrank == 0)
    {
		double *a;//due to the way how C++ stores dynamic two dim array we must consider the matriz as a block, i.e. 
		//as a one dim array.
	    a = new double [n * n];
    	srand(time(NULL));
		//initialization of the matrix with random numbers between 0 and 1
    	for(int i = 0; i < n; i++)
    	  for(int j = 0; j < n; j++)a[i * n + j] = (double)rand() / RAND_MAX;
   
    	//local part of a to the process zero
    	for(int i = 0; i < nl; i++)
    	  for(int j = 0; j < n; j++)al[i][j] = a[i * n + j];
    	
    	for(int i = 1; i < nrproc; i++)
			//send a part of the matrix a to each other process (from zero to each other)
    		MPI_Send(a + i * nl * n, n * nl, MPI_DOUBLE, i, i, com);
		free(a);
	}
	else
	{
	  //receive of a part of matrix a, sent by process zero and store it to local matrix alocal	
	  MPI_Recv(&al[0][0], n * nl, MPI_DOUBLE, 0, mrank, com, stat);
	}
}

void ReadVector(int mrank, int nrproc, int n, double*b, MPI_Comm com, MPI_Status *stat)
{
   //reading the data
    if(mrank == 0)
    {
    	srand(time(NULL));
		//initialization of the vector with random numbers between 0 and 1  
    	for(int i = 0; i < n; i++)b[i] = (double)rand() / RAND_MAX;
    	
    	for(int i = 1; i < nrproc; i++)
    	{
			//send of the vector b to each other process
    		MPI_Send(b, n, MPI_DOUBLE, i, i + 10, com);    		
		}
	}
	else
	{
	  //receive of the vector b, sent by process zero
     MPI_Recv(b, n, MPI_DOUBLE, 0, mrank + 10, com, stat);	
	};
}

void PrintVector(int mrank, int n, double*c)
{
  //printing the result vector
  if(mrank == 0)
  {
	cout<<" Result\n";
	for(int i = 0; i < n; i++)printf("%10.5f\t", c[i]);	
	printf("\n");
  }
};

void Multiply(int n, int nl, double **al, double *b, double *cl)
{
	//computations, matrix vector product
	for(int i = 0; i < nl; i++)
	{
		cl[i] = 0.0;
		for(int j = 0; j < n; j++)cl[i] += al[i][j] * b[j];	
	}
}