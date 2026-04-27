/*
    Example of the non blocking Send and Recv (Isend dhe Irecv).
    
    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    int nproc, myrank;
    int a[10];//the vector of data
    //requests - the vector of the results of the execution of Irecv 
    MPI_Request request;
    MPI_Status status;
    MPI_Comm comm = MPI_COMM_WORLD;
    int flag = 0;

    MPI_Init(&argc, &argv);//initialization
    MPI_Comm_size(comm, &nproc);
    MPI_Comm_rank(comm, &myrank);

    if (myrank == 0) 
    {
     for(int i = 0; i < 10; i++)a[i] = i;//initialization of the vector a
        for(int i = 1; i < nproc; i++)
            //sending a message by use of Isend - isn't a block operation (function)
            MPI_Isend(a, 10, MPI_INT, i, i, comm, &request);
            while (!flag) //waits until completion of sending
            {
                MPI_Test(&request, &flag, &status);//tests whether the sending is completed
                //if it is completed change to 1 the value of flag
            }
    };

    if (myrank != 0) 
    {
      //checking of the come of the message
      MPI_Irecv(a, 10, MPI_INT, 0, myrank, comm, &request);
      while (!flag) //waits until completion of reveiving
      {
          MPI_Test(&request, &flag, &status);//tests whether the receiving is completed
          //if it is completed change to 1 the value of flag
      }
    }
   
    //for the successful communication function Irecv the values are stored into vector a
	printf("Rank -> %d stores into a, a[ %d ] = %d\n", myrank, myrank, a[myrank]); 

    MPI_Finalize();
    return 0;
}
