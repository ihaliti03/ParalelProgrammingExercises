/*
   Write a program that compute the sum of numbers from 1 to n.
   The number n is read by each process (each process has its n) and each process computes its sum. 
   The total sum is sum of the all computed sums, will be computed abd printed.
   
   To compute the sum a function sum(...) is defined.
   
    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int sum(int k);//function prototipe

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
        cout<<" Process "<<0<<" value of n, n = ";cin>>n;
        for(int i = 1; i < nbproc; i++)
           {
             cout<<" Process "<<i<<" value of n, n=";cin>>m;
             MPI_Send(&m, 1, MPI_INT, i, 10, comm);
           }
     }
else
    {
       MPI_Recv(&n, 1, MPI_INT, 0, 10, comm, &status);
     }

//computing the sum by use of the function sum(...)
s = sum(n);

if(myrank != 0) MPI_Send(&s, 1, MPI_INT, 0, 100, comm);
else
   {
     sp = s;
     cout<<" The result from process "<<0<<" is : "<<s<<endl;
     for(int i = 1; i < nbproc; i++)
        {
            MPI_Recv(&s, 1, MPI_INT, i, 100, comm, &status);
            cout<<" The result from process "<<i<<" is : "<<s<<endl;
            sp += s;
         }
      cout<<" The total sum : "<<sp<<endl;
    }

MPI_Finalize();
return 0;
}

int sum(int k){
   int sh = 0;
   while(k > 0 )
      {
        sh += k;
        k--;
      }
   return sh;
 }
