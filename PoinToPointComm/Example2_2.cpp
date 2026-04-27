/*
   Write a program which compute the sum of numbers from 1 to n.
   The number n is the same for all processes, the value is resd as input 
   parameter in program execute.
   Each process compute a part of the sum.
   
   The input is done through the keaboard (through command promt). 
   To compute the sum is used a function sum(...).

    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

//function prototype declaration
long sum(long, long);

int main(int argc, char *argv[])
{

int nbproc, myrank; 
long s = 0, sp = 0, n, nlocal, initial_num, last_num;
double t;
MPI_Comm comm = MPI_COMM_WORLD;
MPI_Status status;

//the value of n is read through command prompt as a input parameter in runtime
//all processes will have the same value of n
n = atoi(argv[1]);

MPI_Init(&argc, &argv);
MPI_Comm_size(comm, &nbproc);
MPI_Comm_rank(comm, &myrank);

//determine the size of the problem for each process
//and each process computes a part of the sum 
nlocal = n / nbproc;//local size of the problem

//computing the sum
t = MPI_Wtime();
nlocal = n / nbproc;//specifies the local number to be calculated for the process
if(nlocal * nbproc < n)nlocal++;//if n is not divisible be nproc, the last process will calculate the remainder numbers
initial_num = nlocal * myrank + 1;//first number assigned to process
last_num = nlocal * (myrank + 1);//last number assigned to process
if (last_num > n)last_num = n;//check if the last number exceeds n

s = sum( initial_num, last_num );

if(myrank !=0)
   {
       MPI_Send(&s, 1, MPI_LONG, 0, 100, comm);
    }
else
   {
     sp = s;
     cout<<" The partial sum from process 0 is : "<<sp<<endl;
     for(int i = 1; i < nbproc; i++)
        { 
            MPI_Recv(&s, 1, MPI_LONG, i, 100, comm, &status);
            cout<<" The partial sum from process "<<i<<" is : "<<s<<endl;
	         sp += s;
         }
      cout<<" The total sum is : "<<sp<<endl;
    }
t = MPI_Wtime() -t;
printf("Elapsed time of process %d is %10.7f\n", myrank, t);

MPI_Finalize();
return 0;
}
long sum(long k1, long k2)
{
   long sh = 0;
   for(long i = k1; i <= k2; i++)sh += i;
   return sh;
}