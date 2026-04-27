/*
   Example 4. All processes works something,
   read the number from the keyboard and if the process is odd then 
   print out the value of the read number, otherwise print out 
   the twice of the read number.
   Date. 07.12.2010
*/ 

#include <iostream>
#include <mpi.h>

using namespace std;
using namespace MPI;


int main(int argc, char *argv[])
{
   int nbproc, myrank;
   int a;

   a=atoi(argv[1]);

   Init(argc, argv);
   nbproc = COMM_WORLD.Get_size();
   myrank = COMM_WORLD.Get_rank();

   if (myrank % 2 == 0)a = 2 * a;
   // the even process calculates the value of double reading
   
   //results
   //cout<<"The result of process  "<<myrank<<" is "<< a<<endl;
   printf("The result of process %d is %d \n", myrank, a);
   Finalize();
   return 0;
}


