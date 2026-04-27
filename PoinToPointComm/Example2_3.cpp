/*
   Write a program which compute the sum of numbers from 1 to n.
   The number n is the same for all processes, the value is resd as input 
   parameter in program execute.
   Each process compute a part of the sum.
   
   The input is done through the keaboard (through command promt). 
   To compute the sum is used a function sum(...).
   Communication is implemented in pairs, 0-1, 2-3, .., 0-2, 4-6, ...
   Number of processes should be a power of 2.

    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

//function prototype declaration
double sum(long, long);

int main(int argc, char *argv[])
{

int nbproc, myrank, d, sh;
double s = 0.0, sp = 0.0, t; 
long nlocal, n, initial_num, last_num;
MPI_Comm comm = MPI_COMM_WORLD;
MPI_Status *status = MPI_STATUS_IGNORE;

//the value of n is read through command prompt as a input parameter in runtime
n = atol(argv[1]);

MPI_Init(&argc, &argv);
MPI_Comm_size(comm, &nbproc);
MPI_Comm_rank(comm, &myrank);

//determine the size of the problem for each process
//and each process computes a part of the sum 
nlocal = n / nbproc;//local size of the problem
if(nlocal * nbproc < n)nlocal++;//if n is not divisible be nproc, the last process will calculate the remainder numbers
//computing the sum

t = MPI_Wtime();
initial_num = nlocal * myrank + 1;//first number assigned to process
last_num = nlocal * (myrank + 1);//last number assigned to process
if (last_num > n)last_num = n;//check if the last number exceeds n

sp = sum( initial_num, last_num );

s = sp;
d = 1; sh = 2;
while (sh <= nbproc )
{
    if(myrank % sh == d)
           MPI_Send(&s, 1, MPI_DOUBLE, myrank - d, 10 + myrank, comm);
    if(myrank % sh == 0)
    {
        MPI_Recv(&sp, 1, MPI_DOUBLE, myrank + d, 10 + d + myrank, comm, status);
        s += sp;
    }
 
    d = d << 1;
    sh = sh << 1;
}
t = MPI_Wtime() -t;

if(myrank == 0)
{
    printf("Sum of numbers from 1 to %d is %20.0f\n", n, s);
    printf("Elapsed time is %10.7f\n", t);
}
MPI_Finalize();
return 0;
}

double sum(long k1, long k2)
{
   double sh = 0;
   for(long i = k1; i <= k2; i++)sh += i;
   return sh;
}