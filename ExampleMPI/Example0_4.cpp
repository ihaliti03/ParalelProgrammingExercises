#include <mpi.h>
#include <iostream>
#include <iomanip>
#include <thread>

#if defined(_WIN32)
    #include <windows.h>
    int getCPU() { return GetCurrentProcessorNumber(); }
    int getPID() { return GetCurrentProcessId(); }
#else
    #include <sched.h>
    #include <unistd.h>
    int getCPU() { return sched_getcpu(); }
    int getPID() { return getpid(); }
#endif

using namespace std;

int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);

    int rank, size;
    char processor[MPI_MAX_PROCESSOR_NAME];
    int name_len;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Get_processor_name(processor, &name_len);

    int cpu = getCPU();
    int pid = getPID();
    auto tid = this_thread::get_id();

    MPI_Barrier(MPI_COMM_WORLD);

    if(rank == 0)
    {
        printf("Rank    Node         CPU(Core)  PID        ThreadID");
        printf("\n----------------------------------------------------------\n");
    }

    MPI_Barrier(MPI_COMM_WORLD);

    printf("%-6d %-15s %-8d %-10d %lu\n", rank, processor, cpu, pid, tid);

    MPI_Finalize();
}