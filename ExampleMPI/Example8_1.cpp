/*
   Parallel program that shows for each process in which core/thread is assigned/run. 
   Manually assigning processes to cores/threads.

    Date: 21.03.2025
*/

#include <mpi.h>
#include <windows.h>  // For CPU core control
#include <iostream>

int main(int argc, char* argv[]) {
    int nprocs, myrank;

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    MPI_Comm_rank(MPI_COMM_WORLD, &myrank);

    // Determine the total number of available cores
    SYSTEM_INFO sysinfo;
    GetSystemInfo(&sysinfo);
    int num_cores = sysinfo.dwNumberOfProcessors;

    // Assign each MPI process to a specific core (round-robin)
    int assigned_core = myrank % num_cores;
    long mask = (long)1 << assigned_core;  
	// Create affinity mask for the core
    SetThreadAffinityMask(GetCurrentThread(), mask);

    // Verify which core this process is running on
    long actual_core = GetCurrentProcessorNumber();

    // Print MPI process and assigned core info
    printf("MPI Process %d assigned to Core %d,", myrank, assigned_core);
    printf(" actually running on Core %d\n", actual_core);
 
    MPI_Finalize();
    return 0;
}
