/*
   Parallel histogram, each procees will contain a local array of bins.

   Communication is implemented in pairs, 0-1, 2-3, .., 0-2, 4-6, ...
   Number of processes should be a power of 2.

   Time complexity analyzes.

    Date. 30.03.2025
    Author. J. Ajdari
*/

#include <iostream>
#include <mpi.h>

using namespace std;

void readnumbers(int, int, long, double*, double&, double&, MPI_Comm);
void printnumbers(long, double*);
void printnumbers(long, double*, long*);
void smartcomm(int, int, long, long*, long*, MPI_Comm);
void simplecomm(int, int, long, long*, long*, MPI_Comm);

int main(int argc, char **argv) 
{ 
    int myrank, nprocs;
    long data_count = atol(argv[1]), bin_count = atol(argv[2]); 
    //n number of measurements, nbin number of bins
    long i, j;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	double *bin_maxes  = (double*)malloc((bin_count + 1) * sizeof(double));
	long *bin_counts  = (long*)malloc(bin_count * sizeof(long));
	long *loc_bin_counts  = (long*)malloc(bin_count * sizeof(long));
	double min_mean, max_mean, bin_width;
            
    MPI_Init(&argc, &argv);
    MPI_Comm_size(comm, &nprocs);
    MPI_Comm_rank(comm, &myrank);
	
	long nloc = data_count / nprocs;
	double *local_data = (double*)malloc(nloc * sizeof(double));

    double timeofread = MPI_Wtime();
    readnumbers(myrank, nprocs, data_count, local_data, min_mean, max_mean, comm);
    timeofread = MPI_Wtime() - timeofread;

	double timeoflocalcomp = MPI_Wtime();
	bin_width = (max_mean - min_mean) / bin_count;
	
	for (i = 0; i < bin_count; i++)
	{
  	  bin_maxes[i] = min_mean + bin_width * i;
	  bin_counts[i] = 0;
	};
	bin_maxes[bin_count] = max_mean;
	
	i= 0;
	while(i < nloc)
	{
		for(j = 1; j <= bin_count; j++)
			if((local_data[i] >= bin_maxes[j - 1]) and (local_data[i] <= bin_maxes[j]))
			{
				bin_counts[j - 1]++;
				break;
			}	
		i++	;	 
	}

    timeoflocalcomp = MPI_Wtime() - timeoflocalcomp;

    double timeofsimplecomm = MPI_Wtime();
    // smart communications, 0-1, 0-2, 0-3,...  
    simplecomm(myrank, nprocs, bin_count, bin_counts, loc_bin_counts, comm);  
    timeofsimplecomm = MPI_Wtime() - timeofsimplecomm;

    double timeofsmartcomm = MPI_Wtime();
	// smart communications, 0-1, 2-3, ..., 0-2, 4-6, ..., 0-4, ...  
    smartcomm(myrank, nprocs, bin_count, bin_counts, loc_bin_counts, comm);  
    timeofsmartcomm = MPI_Wtime() - timeofsmartcomm;

    #ifdef DEBUG
        if(myrank == 0)
        {
            printf("The histogram is");
	        printnumbers(bin_count, bin_maxes, bin_counts);
            }
    #endif
    if(myrank == 0)
    {
        printf("Execution time - with simple communications\n");
	    printf(" Time of read %10.7f sec\n", timeofread);
        printf(" Time of local computation %10.7f sec\n", timeoflocalcomp);
        printf(" Time of communications & results gathering %10.7f sec\n", timeofsimplecomm);
        printf(" Total time %10.7f sec\n\n", timeofread + timeoflocalcomp + timeofsimplecomm);

        printf("Execution time - with smart communications\n");
	    printf(" Time of read %10.7f sec\n", timeofread);
        printf(" Time of local computation %10.7f sec\n", timeoflocalcomp);
        printf(" Time of communications & results gathering %10.7f sec\n", timeofsmartcomm);
        printf(" Total time %10.7f sec\n\n", timeofread + timeoflocalcomp + timeofsmartcomm);
    }

    free(local_data); free(bin_maxes); free(bin_counts);free(loc_bin_counts);
     
    MPI_Finalize();	
    
    return 0;
}


void readnumbers(int rank, int size, long n, double *al, double &min, double &max, MPI_Comm com)
{
	MPI_Status *ignore = MPI_STATUS_IGNORE;
    long nl = n / size;
	if(rank == 0)
    {
		min = rand(); max = 0.0;
		double *a = (double *)malloc(n * sizeof(double));
        long i;
        srand(time(NULL));
        for(int i = 0; i < n; i++)
		{
			a[i] = (rand() % 10000) / 100.0;
			if(min > a[i])min = a[i];
			if(max < a[i])max = a[i];
		}

        #ifdef DEBUG
			printf("Minimum value is %5.2f\n", min);
			printf("Maximum value is %5.2f\n", max);
		#endif

        for(int i = 0; i < nl; i++)al[i] = a[i];
        for(int i = 1; i < size; i++)
            MPI_Send(a + i * nl, nl, MPI_DOUBLE, i, i, com);

		#ifdef DEBUG
			printf("The measurements are");
			printnumbers(n, a);
			printf("\n");
		#endif

	    free(a);	
    }
    else
        MPI_Recv(al, nl, MPI_DOUBLE, 0, rank, com, ignore);
	
	if(rank != 0)
	{
		MPI_Recv(&min, 1, MPI_DOUBLE, 0, rank + 10, com, ignore);
		MPI_Recv(&max, 1, MPI_DOUBLE, 0, rank + 20, com, ignore);
	}
	else
		for(int i = 1; i < size; i++)
		{
			MPI_Send(&min, 1, MPI_DOUBLE, i, i + 10, com);	
			MPI_Send(&max, 1, MPI_DOUBLE, i, i + 20, com);		
		};
};

void simplecomm(int rank, int size, long bcount, long *bin_c, long *l_bin_c, MPI_Comm com)
{
    MPI_Status *ignore = MPI_STATUS_IGNORE;
    if(rank != 0)
        MPI_Send(bin_c, bcount, MPI_LONG, 0, rank, com);
    else
    {
        for(long i = 1; i < size; i++)
        {
            MPI_Recv(l_bin_c, bcount, MPI_LONG, i, i, com, ignore);
            for(long j = 0; j < bcount; j++)bin_c[j] += l_bin_c[j];
        }
    } 
};

void smartcomm(int rank, int size, long bcount, long *bin_c, long *l_bin_c, MPI_Comm com)
{
    MPI_Status *ignore = MPI_STATUS_IGNORE;
    int d = 1, sh = 2;

    while (sh <= size)
    {
        if(rank % sh == d)
            MPI_Send(bin_c, bcount, MPI_LONG, rank - d, 10 + rank, com);
        if(rank % sh == 0)
        {
            MPI_Recv(l_bin_c, bcount, MPI_LONG, rank + d, 10 + d + rank, com, ignore);
            for(long j = 0; j < bcount; j++)bin_c[j] += l_bin_c[j];
        } 
        d = d << 1;
        sh = sh << 1;
    } 
};



void printnumbers(long n, double *b, long *a)
{
	printf("\n");
	for(long i = 0; i < n; i++)printf("%5.2f\t%5.2f\t\t%d\n", b[i], b[i + 1], a[i]);
	printf("\n");	
};

void printnumbers(long n, double *a)
{
	printf("\n");
	for(long i = 0; i < n; i++)printf("%5.2f\t", a[i]);
	printf("\n");	
};
