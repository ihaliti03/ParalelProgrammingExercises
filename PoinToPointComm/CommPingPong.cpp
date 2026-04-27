/*
  Write a program where two processes, epeatedly sends and receives a message. 
  ncluding the timing, we want to measure the needed time for receiving a message.
  Experimet how the receiving time will changes depending on message size.
  The example should be executed only with two processe
  
  Date. 30.03.2025
  Author. J. Ajdari
*/


#include <iostream>
#include <mpi.h>
#include <cstring>

using namespace std;

int main(int argc, char *argv[])
{
int numtasks, rank, dest, source, tag=1;
char pingmsg[100], pongmsg[100], buff[200];
double elapsedtime = 0.0;
MPI_Comm comm = MPI_COMM_WORLD;
MPI_Status *status = MPI_STATUS_IGNORE;

MPI_Init(&argc, &argv);
MPI_Comm_size(comm, &numtasks);
MPI_Comm_rank(comm, &rank);

if (rank == 0) 
{   /* sending Ping, receiving Pong */
  dest = 1;
  source = 1;
  elapsedtime = -MPI_Wtime();
  MPI_Send(argv[1], strlen(argv[1])+1, MPI_CHAR, dest, tag, comm);
  MPI_Recv(buff, strlen(argv[2])+1, MPI_CHAR, source, tag, comm, status);
  elapsedtime += MPI_Wtime();
  cout<<"Rank 0 sends: "<<argv[1]<<" & receives: "<< buff<<endl;
  cout<<"Elapsed time for process 0  - sending/receving time  "<<elapsedtime<<endl;
}
else 
if (rank == 1) 
{ /* receiving Ping, sending Pong */
  dest = 0;
  source = 0;
  MPI_Recv(buff, strlen(argv[1])+1, MPI_CHAR, source, tag, comm, status);
  cout<<"Rank 1 receives: "<<buff<<" & sends: "<<argv[2]<<endl;
  MPI_Send(argv[2], strlen(argv[2])+1, MPI_CHAR, dest, tag, comm);
}

MPI_Finalize();
return 0;
}
