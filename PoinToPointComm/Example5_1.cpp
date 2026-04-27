/*
Sum of vector's components.

  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs;
    int n = atoi(argv[1]), localn;//n vector's dimension
    double *a, *alocal, s = 0, sp = 0;
    MPI_Status status;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
   
	a = (double *)malloc(n * sizeof(double));  
	
    localn = n / nprocs;
	if (n % nprocs == 0)localn = n / nprocs;
	else localn = 1 + n / nprocs;// in dimension is not multiple of number of processes
	if (myrank == nprocs - 1) localn = n % nprocs;//local dimension for the last process
        
    alocal = (double *)malloc(localn * sizeof(double));
          
    if(myrank == 0)
    {
    	srand(time(NULL));
    	for(int i = 0; i < n; i++)a[i] = (double)rand() / RAND_MAX;
    	
    	for(int i = 0; i < localn; i++)alocal[i] = a[i];//local vector of the null process
		
		int corrlocal = localn;
    	   	
    	for(int i = 1; i < nprocs; i++)// send a part of vector to each process
    	{
			if (i == nprocs - 1)corrlocal = n % nprocs;
    		//MPI_Send(&a[i * localrow], localrow, MPI_DOUBLE, i, i, MPI_COMM_WORLD);
    		MPI_Send(a + i * localn, corrlocal, MPI_DOUBLE, i, i, comm);
    	}	  
    }
    else
		MPI_Recv(alocal, localn, MPI_DOUBLE, 0, myrank, comm, &status);
        
    for(int i = 0; i < localn; i++)sp += alocal[i];
         
    if(myrank != 0)
	      MPI_Send(&sp, 1, MPI_DOUBLE, 0, myrank, comm);	
    else
    {
    	s = sp;
		for(int i = 1; i < nprocs; i++)
		{
			MPI_Recv(&sp, 1, MPI_DOUBLE, i, i, comm, &status);	
			s += sp;
		}
    	 
    }
    
    if(myrank == 0)printf(" Results %10.5f\n", s);   
    	     	
	    
    free(a); free(alocal); 
     
    MPI_Finalize();	
    
    return 0;
}

