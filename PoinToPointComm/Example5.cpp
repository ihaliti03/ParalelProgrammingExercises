/*
   Write a program that computes the sum of components of the vector A with dimension n.  
   The dimension n of the vector is read through the keyboard. 
   The vector components are read through function getdata.
   Number of vector's components is a multiple of the number of processes.

    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>
#define max 1000

using namespace std;

int main(int argc, char *argv[])
{

  int nbproc, myrank;
  long n, nlocal;
  double s = 0, sp = 0;
  MPI_Status status;
  MPI_Comm comm = MPI_COMM_WORLD;

  //prototype function
  //function that read vector components
  void getdata(int , long& , double []);
  //function which compute the sum
  double sum(int , double []);

  //the number of components, vector dimension
  n = atoi(argv[1]);
   double a[n];

  MPI_Init(&argc, &argv);
  MPI_Comm_size(comm, &nbproc);
  MPI_Comm_rank(comm, &myrank);

  if(myrank == 0)
    {
     //reading of the vector
     getdata( myrank, n, a);
     nlocal = n /nbproc;// the number of local components
     //sends a part of the vector to 
      for(int i = 0; i < nbproc; i++)
         //sending of the number of the local components nlocal
         MPI_Send(&nlocal, 1, MPI_LONG, i, 50, comm);
     };

  //receiving of the number of local components 
  MPI_Recv(&nlocal, 1, MPI_LONG, 0, 50, comm, &status);

  double b[nlocal];//declaration of a local vector for each process

  if(myrank == 0)
  {
   for(int i = 0; i < nbproc; i++)
       //sending a part of the vector to each process
       // nlocal elements for each process
       //MPI_Send(&a[i*nlocal], nlocal, MPI_DOUBLE, i, 100, comm);
	   MPI_Send(a + i * nlocal, nlocal, MPI_DOUBLE, i, 100, comm);
  };
  //reseving of a part of the vector
  MPI_Recv(b, nlocal, MPI_DOUBLE, 0, 100, comm, &status);

  s = sum(nlocal, b);//calculation of the sum

  if(myrank == 0)
  {
   sp = s;
   for(int i = 1; i < nbproc; i++)
   {
     //collection of the results
     MPI_Recv(&s, 1, MPI_DOUBLE, i, 50, comm, &status);
     sp += s;
   }
   cout<<" The result is : "<<sp<<endl;
  }
  else
  { 
   //sending the results
   MPI_Send(&s, 1, MPI_DOUBLE, 0, 50, comm);
  }

  MPI_Finalize();
  return 0;
}

//function which read vector's components 
void getdata(int rank, long& n, double a[]){
        if(rank == 0){
                        cout<<endl;
                        cout<<" Read of the input data \n";
                        for(int i = 0; i < n; i++){
                        cout<<" A["<<i<<"]=";cin>>a[i];
                                }
                         cout<<" Reading ended \n Thank you \n";
        }
}

//Function which compute the sum
double sum(int nelem, double c[]){
   double s = 0;
   for(int i = 0; i < nelem; i++)s += c[i];
   return s;
}
