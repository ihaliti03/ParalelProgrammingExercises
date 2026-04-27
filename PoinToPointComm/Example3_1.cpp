/*
   Write a program that computes the integral of the function f by use of trapozoidal rule. 
   Integration interval is [a, b].
   Each procees should compute a part of the integral, and the local
   results will be collected to the global result. For global area is used a function.
             
    Date. 30.03.2025
    Author. J. Ajdari
*/
#include <iostream>
#include <mpi.h>

using namespace std;

double tarea(int, double, double, double);
double f(double);
void areacollection(int, int, double);

int main(int argc, char** argv)
{
	int myrank, mysize;
	int n = atoi(argv[1]), nloc;
	double a = atof(argv[2]), b = atof(argv[3]);
	double aloc, bloc, hloc, h, arealoc;
	MPI_Comm comm = MPI_COMM_WORLD;
	MPI_Status *status = MPI_STATUS_IGNORE;
	
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &mysize);
    MPI_Comm_rank(comm, &myrank);
	
	nloc = n / mysize;
	h = (b - a) / n;
	hloc = (b - a) / mysize;
	
	aloc = a + myrank * hloc;
	bloc = aloc + hloc;
	arealoc = tarea(nloc, aloc, bloc, h);
	
	areacollection(myrank, mysize, arealoc);
	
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
};

void areacollection(int mr, int ms, double s)
{
	if(mr != 0)
		MPI_Send(&s, 1, MPI_DOUBLE, 0, mr, MPI_COMM_WORLD);
	else
	{
		double area = s;
		for(int i = 1; i < ms; i++)
		{
			MPI_Recv(&s, 1, MPI_DOUBLE, i, i, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			area += s;
		}
		printf(" Result is %10.5f\n", area);
	}	
	
};

