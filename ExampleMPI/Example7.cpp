/*
   Example 9.
   Example where each process (processing element, processor or core) 
   calculates different calculations.
            
   Date. 21.10.2023  
*/

#include <iostream>
#include <mpi.h>
#include <ctime>

using namespace std;

double product(int, double*);
double sum(int, double*);
double maximum(int, double*);
void haar(int, double*);

int main(int argc, char **argv) {
    
    int myrank, nprocs, n;
    double timetocomp, result, *a;
    
    MPI_Init(&argc, &argv);//MPI_Init(NULL, NULL);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    n = atoi(argv[1]);
    
    a = (double*)malloc(n * sizeof(double));
    
    srand(time(NULL));
    for(int i = 0; i < n; i++)a[i] = (double)rand() / RAND_MAX;
    
    timetocomp = MPI_Wtime();
	// timetocomp = - MPI_Wtime();
    switch (myrank) 
    {
     case 0:
     	result = product(n, a);
     	break;
     case 1:
     	result = sum(n, a);
     	break;
     case 2:
     	result = maximum(n, a);
     	break;
     case 3:
	 	haar(n, a);
     	break;
     default:
      printf("My name is %d and I was free\n", myrank);  
	}
    //timetocomp += MPI_Wtime();
	timetocomp = MPI_Wtime() - timetocomp;
    
    printf("Hello from processor %d of %d, my execution time is %10.5f\n", myrank, nprocs, timetocomp);
    
	free(a); 
    MPI_Finalize();	
    
    return 0;
}

double product(int k, double *b)
{
	double prod = b[--k];
	k--;
	while(k > -1)prod *= b[k--];
	return prod;
};
double sum(int k, double *b)
{
	double s = b[--k];
	k--;
	while(k > -1)s += b[k--];
	return s;	
};
double maximum(int k, double *b)
{
	double max = b[--k];
	k--;
	while(k > -1)
	{
		if(b[k] > max)max = b[k];
		k--;
	}
	return max;
};
void haar(int k, double *b)
{
	double *c;
	c = (double*)malloc(k * sizeof(double));
	for(int i = 0; i < k/2; i++)
	{
		c[i] = (b[2 * i] + b[2 * i + 1]) / 2;
		c[i + k / 2] = 	c[i] - b[2 * i + 1];
	}
	for(int i = 0; i < k; i++)c[i] = b[i];
	free(c);
};