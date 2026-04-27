/*
    Parallel program that shows for each process in which core/thread is assigned/run.

    Date: 21.03.2025
*/

#include <mpi.h>
#include <iostream>

#if defined(_WIN32)
    #include <windows.h>
#else
    #include <sched.h>
#endif

int getCPU()
{
#ifdef _WIN32
    return GetCurrentProcessorNumber();
#else
    return sched_getcpu();
#endif
}

int main(int argc, char* argv[]) {
    int nprocs, myrank;
    char processor[MPI_MAX_PROCESSOR_NAME];
    int name_len;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);
    MPI_Get_processor_name(processor, &name_len);

    // Get the core number the process is running on
    printf("MPI Process %d is running on %s and Core %d\n", myrank, processor, getCPU());// Prints core info
    
    MPI_Finalize();
    return 0;
}
