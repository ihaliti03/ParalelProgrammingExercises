/*
  Sum of two vectors.

  Date. 30.03.2025
  Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

int main(int argc, char **argv) {
    
    int myrank, nprocs;
    int n = atoi(argv[1]), localn;//n dimensioni i vektorit
    double *a, *b, *c, *alocal, *blocal, *clocal;
    MPI_Status *status = MPI_STATUS_IGNORE;
    MPI_Comm comm = MPI_COMM_WORLD;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
    
    localn = n / nprocs;
    
    a = (double *)malloc(n * sizeof(double));
    b = (double *)malloc(n * sizeof(double));
    c = (double *)malloc(n * sizeof(double));
    
    alocal = (double *)malloc(localn * sizeof(double));
    blocal = (double *)malloc(localn * sizeof(double));
    clocal = (double *)malloc(localn * sizeof(double));
       
    if(myrank == 0)
    {
    	srand(time(NULL));
    	for(int i = 0; i < n; i++)
    	{
    	   a[i] = (double)rand() / RAND_MAX;
    	   b[i] = (double)rand() / RAND_MAX;
    	}
    	
    	for(int i = 0; i < localn; i++)
    	  {
    	    alocal[i] = a[i];
    	    blocal[i] = a[i];
    	  }
    	   	
    	for(int i = 1; i < nprocs; i++)
    	{
    		//MPI_Send(&a[i * localrow], localrow, MPI_DOUBLE, i, i, MPI_COMM_WORLD);
    		MPI_Send(a + i * localn, localn, MPI_DOUBLE, i, i, comm);
			MPI_Send(b + i * localn, localn, MPI_DOUBLE, i, i + 10, comm);
    	}	  
    }
    else
    {
		MPI_Recv(alocal, localn, MPI_DOUBLE, 0, myrank, comm, status);
		MPI_Recv(blocal, localn, MPI_DOUBLE, 0, myrank + 10, comm, status);
    }
        
    for(int i = 0; i < localn; i++)clocal[i] = alocal[i] * blocal[i];
         
    if(myrank != 0)
	      MPI_Send(clocal, localn, MPI_DOUBLE, 0, myrank, comm);	
    else
    {
    	for(int i = 0; i < localn; i++)c[i]=clocal[i];
		  for(int i = 1; i < nprocs; i++)
    	  MPI_Recv(c+ i * localn, localn, MPI_DOUBLE, i, i, comm, status);	
    }
    
    if(myrank == 0)
    {
		  printf(" Results\n");   
    	for (int i = 0; i < n; i++)printf(" %10.5f\t", c[i]);
    	printf("\n");     	
    }
	    
    free(a); free(b); free(c); free(alocal); free(blocal); free(clocal);
     
    MPI_Finalize();	
    
    return 0;
}

