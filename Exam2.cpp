/*
   Write a program which maximum element of the array of dimension n.
      
   The input is done through the keaboard (through command promt). 
   To find the local max is used a function localmax(...).
   To find the global max are used two functions, max_simplecomm(...) with 
   communication through the process zero like a master process and 
   max_smartcomm(...), with communication in pairs.
   Communication is implemented in pairs, 0-1, 2-3, .., 0-2, 4-6, ...
   The result is printed by process zero.
   Number of processes should be a power of 2.

    Date. 30.03.2026
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

void readvector(long, long, int, int, long*, MPI_Comm, MPI_Status);
long localmax(long, long*);
long max_simplecomm(long, int, int, MPI_Comm, MPI_Status);
long max_smartcomm(long, int, int, MPI_Comm, MPI_Status);
void print(long);

int main(int argc, char** argv)
{
	int nproc, myrank;
	long n = atol(argv[1]), nl; 
	long* localarr, lmax, globalmax;

	MPI_Comm comm = MPI_COMM_WORLD;
	MPI_Status ignore;
	
	MPI_Init(&argc, &argv);
	MPI_Comm_size(comm, &nproc);
	MPI_Comm_rank(comm, &myrank);
	
	nl = n / nproc;
	localarr = (long*)malloc(nl * sizeof(long));
	
	readvector(n, nl, myrank, nproc, localarr, comm, ignore);
	
	lmax = localmax(nl, localarr);

	globalmax = max_simplecomm(lmax, myrank, nproc, comm, ignore);

	if(myrank == 0)
	{
		printf("Communication through simple method: \n");
		print(globalmax);
	};
	
	globalmax = max_smartcomm(lmax, myrank, nproc, comm, ignore);


	if(myrank == 0)
	{
		printf("Communication through smart method: \n");
		print(globalmax);
	};
	
	free(localarr);
	MPI_Finalize();
	return 0;
}

void readvector(long m, long ml, int mrank, int nproc, long* al, MPI_Comm com, MPI_Status ign)
{
	if(mrank == 0)
	{
		long *a = (long*)malloc(m * sizeof(long));
		long i;
		srand(time(NULL));
		for(i = 0; i < m; i++)
		{
			a[i] = rand() % 10000;
			if(i < ml)al[i] = a[i];
		}
		for(i = 1; i < nproc; i++)
			MPI_Send(a + i * ml, ml, MPI_LONG, i, i, com);
		free(a);
	}
	else
		MPI_Recv(al, ml, MPI_LONG, 0, mrank, com, &ign);	
};

long localmax(long k, long *al)
{
 long sll = al[0];
 for(long i = 1; i < k; i++)if(al[i] > sll) sll = al[i];
 return sll;
};

long max_simplecomm(long locs, int rank, int np, MPI_Comm com, MPI_Status ign)
{
    long sglobal;
    if(rank != 0)
		MPI_Send(&locs, 1, MPI_LONG, 0, rank, com);
	else
	{
		sglobal = locs;
		for(int i = 1; i < np; i++)
		{
			MPI_Recv(&locs, 1, MPI_LONG, i, i, com, &ign);
			if (sglobal < locs)sglobal = locs;
		}
	}
    return sglobal;
};

long max_smartcomm(long sglobal, int rank, int np, MPI_Comm com, MPI_Status ign)
{
    long slr;
	int d = 2, step = 1;

	while(d <= np)
	{
		if(rank % d == 0)
		{
			MPI_Recv(&slr, 1, MPI_LONG, rank + step, rank + step, com, &ign);
			if(sglobal < slr) sglobal = slr;
		}
		else
		if(rank % d == step)
			MPI_Send(&sglobal, 1, MPI_LONG, rank - step, rank, com);
		d <<= 1;
		step <<= 1;
	}
    return sglobal;
};

void print(long s)
{
	printf("The max number between given numbers is: %ld\n",  s);
}		
   