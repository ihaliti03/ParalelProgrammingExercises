/*
   Write a program that compute the sum of numbers from 1 to n.
   The number n is read by each process (each process has its n) and each process computes its sum. 
   The total sum is sum of the all computed sums. Compute and print the final sum.
   
    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{

int nbproc, myrank, s = 0, sp = 0, n;
MPI_Comm comm = MPI_COMM_WORLD;
MPI_Status status;

MPI_Init(&argc, &argv);
MPI_Comm_size(comm, &nbproc);
MPI_Comm_rank(comm, &myrank);
if(myrank == 0)
    {
        int m;
        cout<<" Process "<<0<<" value of n, n=";cin>>n;
        for(int i = 1; i < nbproc; i++)
           {
             cout<<" Process "<<i<<" value of n, n=";cin>>m;
             //the reading is done from process 0 and the read value is sent to another process
             MPI_Send(&m, 1, MPI_INT, i, 10 + i, comm);
           }
     }
else
    {
       //the other process (not zero) receives the mesage (number) sent by process zero 
       MPI_Recv(&n, 1, MPI_INT, 0, 10 + myrank, comm, &status);
     }

//computing the sum, each process compute its sum
for(int i = 1; i <= n; i++)s += i;

//the processes send the computed result to process zero, and process zero collect the results and computes global sum

if(myrank == 0)
   {
	 sp = s;
	 cout<<" The result from process "<<0<<" is : "<<s<<endl;
     for(int i = 1; i < nbproc; i++)
        {
            //process zero receives results from other processes
            MPI_Recv(&s, 1, MPI_INT, i, 100 + i, comm, &status);
            cout<<" The result from process "<<i<<" is : "<<s<<endl;
            sp += s;//process zero collects the sums and computes global sum
         }
      cout<<" The total sum is : "<<sp<<endl;
    }
else MPI_Send(&s, 1, MPI_INT, 0, 100 + myrank, comm);

MPI_Finalize();
return 0;
}
