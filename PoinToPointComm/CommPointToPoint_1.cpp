/*
    Example of sending a character from a process to another process.
    The example should be executed only with two processes.
    
    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
  {
     int numtasks, rank, dest, source, tag=1;
     char inmsg, outmsg='X';
     MPI_Comm comm = MPI_COMM_WORLD;
     MPI_Status stat;

     MPI_Init(&argc, &argv);
     MPI_Comm_size(comm, &numtasks);
     MPI_Comm_rank(comm, &rank);

if (rank == 0) {
               //the part which will be executed only on process zero 
               dest = 1;
               //process zero sends a character (a symbol) to process one
               MPI_Send(&outmsg, 1, MPI_CHAR, dest, tag, comm);
               cout<<"Rank0 send:  " << outmsg <<endl;
               source = 1;
               //process zero receives a character (a symbol) from process one
               MPI_Recv(&inmsg, 1, MPI_CHAR, source, tag, comm, &stat);
  }
else 
   if (rank == 1) {
              //pthe part which will be executed only on process one 
              source = 0; 
              //process one receives a character (a symbol) from process zero
              MPI_Recv(&inmsg, 1, MPI_CHAR, source, tag, comm, &stat);
              cout<<"Rank1 pranon: "<< inmsg << endl;
              dest = 0;
              //process one sends a character (a symbol) to process zero
              MPI_Send(&outmsg, 1, MPI_CHAR, dest, tag, comm);
  }
 MPI_Finalize();
 return 0;
}
