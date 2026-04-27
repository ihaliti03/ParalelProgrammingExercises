/*
   Write a program that computes the integral of the function f by use of trapozoidal rule. 
   Integration interval is [a, b].
   Each procees should compute a part of the integral, and the local
   results will be collected to the global result.
             
    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

double tarea(int, double, double, double);
double f(double);

int main(int argc, char** argv)
{
	int myrank, mysize;
	int n = atoi(argv[1]), nloc;//n  is total number of point, nloc is local number of points
	double a = atof(argv[2]), b = atof(argv[3]);
	double aloc, bloc, hloc, h, arealoc;
	MPI_Comm comm = MPI_COMM_WORLD;
    MPI_Status *status = MPI_STATUS_IGNORE;
	
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &mysize);
    MPI_Comm_rank(comm, &myrank);
	
	nloc = n / mysize;//local number of points
	h = (b - a) / n;// distance of calculation
	hloc = (b - a) / mysize;//local segement (part) of integral calculation
	
	aloc = a + myrank * hloc;// begin of the local segement
	bloc = aloc + hloc;//end of the local segment
	arealoc = tarea(nloc, aloc, bloc, h);//call of the trapeaoid rule (function tarea)
    // for local computation, each process will calculate a part
	
	if(myrank != 0)
		MPI_Send(&arealoc, 1, MPI_DOUBLE, 0, myrank, comm);
	else
	{
		double area = arealoc;//area accumulation of the calculation of the process 0 
		for(int i = 1; i < mysize; i++)
		{
			MPI_Recv(&arealoc, 1, MPI_DOUBLE, i, i, comm, status);
			area += arealoc;//area accumulation of the calculation of each non zero process 
		}
		printf(" Result is %10.5f\n", area);
	}
	
	MPI_Finalize();
	return 0;
}

double tarea(int k, double al, double bl, double hl)
{
  double sl = (f(al) + f(bl)) / 2;
  al = al + hl; bl = bl - hl;
  while (al <= bl)
  {
	  sl += f(al);
	  al += hl;
  }
  return sl * hl;
    
};
double f(double x)
{
	return x*x;
}


