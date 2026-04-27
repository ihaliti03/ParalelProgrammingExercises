/*
    Parallel Odd-Even sort, MPI implementation
	
    Author: Jaumin Ajdari
	Version 1.
    Date : 05.04.2026

*/

#include <iostream>
#include <mpi.h> // MPI library
#include <ctime>

using namespace std;

void CompareSplit(int, int*, int*, int);//Mergesort function
void print(int, int, int, int *, MPI_Comm);

  // Compare function, compares two elements
int IncOrder(const void *e1, const void *e2)
  {
    return (*((int *)e1) - *((int *)e2));
  }

// main function
int main(int argc, char *argv[]) 
{ 
   int n = atoi(argv[1]), nlocal, oddrank, evenrank, i;         
   int comm_sz, my_rank;      
   int *elmnts, *relmnts; 
   MPI_Comm comm = MPI_COMM_WORLD;
   MPI_Status status;
   
   double trandom, trandommax, tsort, tsortmax; 
 
   MPI_Init(&argc, &argv); 
   MPI_Comm_size(comm, &comm_sz); 
   MPI_Comm_rank(comm, &my_rank);  
 
   nlocal = n / comm_sz; 
 
   elmnts  = new int[nlocal]; 
   relmnts = new int[nlocal];
 
   srand(my_rank + 1); 
   for (i = 0; i < nlocal; i++)elmnts[i] = rand() % 1000;

#ifdef DEBUG	
	print(my_rank, n, nlocal, elmnts, comm);
#endif   

    // local sort
    qsort(elmnts, nlocal, sizeof(int), IncOrder);

    // determine the process in communication 
   if((my_rank % 2) == 0) { //even phase
     oddrank  = my_rank - 1; 
     evenrank = my_rank + 1; 
   } 
   else { //odd phase
     oddrank  = my_rank + 1; 
     evenrank = my_rank - 1; 
   } 
 
   if(oddrank == -1 || oddrank == comm_sz)oddrank = MPI_PROC_NULL; 
   if(evenrank == -1 || evenrank == comm_sz)evenrank = MPI_PROC_NULL; 

   for (i = 0; i < comm_sz - 1; i++) 
   { 
     if (i%2 == 1) //odd phase
      {
       MPI_Sendrecv(elmnts, nlocal, MPI_INT, oddrank, 1, relmnts, nlocal, MPI_INT, oddrank, 1, comm, &status);
       if(oddrank != MPI_PROC_NULL) CompareSplit(nlocal, elmnts, relmnts, my_rank < oddrank);
      }
     else //even phase
      {
       MPI_Sendrecv(elmnts, nlocal, MPI_INT, evenrank, 1, relmnts, nlocal, MPI_INT, evenrank, 1, comm, &status);
	   if(evenrank != MPI_PROC_NULL)CompareSplit(nlocal, elmnts, relmnts, my_rank < evenrank);
      }
   } 

#ifdef DEBUG	
	printf("Sort, %d : ",my_rank);
	for(i=0;i<nlocal;i++)printf("%d,",elmnts[i]);printf("\n");
	
	print(my_rank, n, nlocal, elmnts, comm);
#endif

   delete [] elmnts, relmnts;
   MPI_Finalize(); 
	
   return 0;
  } 
  
  void CompareSplit(int nlocal, int *elmnts, int *relmnts, int keepsmall) 
  { 
    int i, j, k; 
    int *wspace = new int [nlocal];
   
    for (i = 0; i < nlocal; i++)
     wspace[i] = elmnts[i];

    if (keepsmall) 
	{  
      for (i = j = k = 0; k < nlocal; k++)
	    if (wspace[i] < relmnts[j])
          elmnts[k] = wspace[i++];
       else
          elmnts[k] = relmnts[j++];
    }
   else { 
     for (i = k = j = nlocal-1; k >= 0; k--) 
		if (wspace[i] >= relmnts[j])
         elmnts[k] = wspace[i--];
        else
          elmnts[k] = relmnts[j--];
    }
   delete [] wspace;
  } 
 
#ifdef DEBUG 
  void print(int myrank, int n, int nlocal, int *alocal, MPI_Comm com)
  {
	  int *a = new int[n];
	  MPI_Gather(alocal, nlocal, MPI_INT, a, nlocal, MPI_INT, 0, com);
	  
	  if(myrank == 0)
	  {
		 for (int i = 0; i < n; i++)printf("%d\t",a[i]);
		 printf("\n");
	  }
	  delete [] a;
  }
#endif
