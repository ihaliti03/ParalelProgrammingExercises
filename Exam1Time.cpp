/*
	   Write a program which compute the sum of numbers from 1 to n.
   The number n is the same for all processes, the value is resd as input 
   parameter in program execute.
   Each process compute a part of the sum.
   
   The input is done through the keaboard (through command promt). 
   To compute the local sum is used a function localSum(...).
   To compute the global sum are used two functions, sum_simplecomm(...) with 
   communication through the process zero like a master process and 
   sum_smartcomm(...), with communication in pairs.
   Communication is implemented in pairs, 0-1, 2-3, .., 0-2, 4-6, ...
   The result is printed by process zero.
   Number of processes should be a power of 2.

   Time measurment.

    Date. 30.03.2026
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

long localSum(long, long);
long sum_simplecomm(long, int, int, MPI_Comm, MPI_Status*);
long sum_smartcomm(long, int, int, MPI_Comm, MPI_Status*);
void print(long, long);

int main(int argc, char** argv)
{
	int nproc, myrank;
	long n = atol(argv[1]), sl, s, nl, fn, ln; 
	double simpletime, smarttime, loccomp;

	MPI_Comm comm = MPI_COMM_WORLD;
	MPI_Status *ignore = MPI_STATUS_IGNORE;
	
	MPI_Init(&argc, &argv);
	MPI_Comm_size(comm, &nproc);
	MPI_Comm_rank(comm, &myrank);
	
	loccomp = MPI_Wtime();
	nl = n / nproc;
	fn = myrank * nl + 1;
	ln = (myrank + 1) * nl;
	
	sl = localSum(fn, ln);

	loccomp = MPI_Wtime() - loccomp;

	simpletime = MPI_Wtime();
	s = sum_simplecomm(sl, myrank, nproc, comm, ignore);
	simpletime = MPI_Wtime() - simpletime;


	smarttime = MPI_Wtime();	
	s = sum_smartcomm(sl, myrank, nproc, comm, ignore);
	smarttime = MPI_Wtime() - smarttime;

	if(myrank == 0) 
	{
		print(n,s);
		printf("Time for local calculations: %lf seconds\n", loccomp);
		printf("Time for simple communication: %lf seconds\n", simpletime);
		printf("Time for smart communication: %lf seconds\n", smarttime);
	}
		
	MPI_Finalize();
	return 0;
}

long localSum(long k, long l)
{
 long sll = 0;
 for(long i = k; i <= l; i++)sll += i;
 return sll;
};

long sum_simplecomm(long locs, int rank, int np, MPI_Comm com, MPI_Status*ign)
{
    long sglobal;
    if(rank != 0)
		MPI_Send(&locs, 1, MPI_LONG, 0, rank, com);
	else
	{
		sglobal = locs;
		for(int i = 1; i < np; i++)
		{
			MPI_Recv(&locs, 1, MPI_LONG, i, i, com, ign);
			sglobal += locs;
		}
	}
    return sglobal;
};

long sum_smartcomm(long sglobal, int rank, int np, MPI_Comm com, MPI_Status*ign)
{
    long slr;
	int d = 2, step = 1;

	while(d <= np)
	{
		if(rank % d == 0)
		{
			MPI_Recv(&slr, 1, MPI_LONG, rank + step, rank + step, com, ign);
			sglobal += slr;
		}
		else
		if(rank % d == step)
			MPI_Send(&sglobal, 1, MPI_LONG, rank - step, rank, com);
		d <<= 1;
		step <<= 1;
	}
    return sglobal;
};

void print(long n, long s)
{
	printf("The sum of numbers from 1 to %ld is: %ld\n", n, s);
}		
   