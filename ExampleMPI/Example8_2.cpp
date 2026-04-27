/*
   Parallel program that shows for each process in which core/thread is assigned/run. 
   Manually assigning processes to cores/threads.

    Date: 21.03.2025
*/

#include <mpi.h>
#include <windows.h>  // For SetThreadAffinityMask() and GetCurrentProcessorNumber()
#include <iostream>

int main(int argc, char* argv[]) {
    int nprocs, myrank;
 
    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

    // Determine the total number of logical processors (threads)
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    int num_logical_processors = sysinfo.dwNumberOfProcessors;

    // Assign each MPI process to a specific logical processor (thread)
    int assigned_thread = myrank % num_logical_processors;
    long mask = (long)1 << assigned_thread;
    // Create affinity mask for the thread
    SetThreadAffinityMask(GetCurrentThread(), mask);

    // Verify which logical processor (thread) this process is running on
    long actual_thread = GetCurrentProcessorNumber();

    // Print MPI process and assigned thread info
    printf("MPI Process %d assigned to Logical Processor %d", myrank, assigned_thread); 
    printf(", actually running on Logical Processor %d\n", actual_thread);

    MPI_Finalize();
    return 0;
}
