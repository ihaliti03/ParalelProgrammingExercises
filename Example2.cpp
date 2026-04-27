/*
   Parallel program where each process calculates something separately.

    Author: J. Ajdari
    Date: 19.03.2026

*/
#include <iostream>
#include <mpi.h>
#include <cmath>

//prototype of the sum function
long sum(int);
long sum2(int);
long sum3(int);
double sumsin(int);
double sumcos(int);
double sumsin2(int);
double sumcos2(int);

int main(int argc, char* argv[])
{
	int nproc, myrank, n = atoi(argv[1]);
	long local_sum;
    double local_sum2;
	MPI_Comm comm = MPI_COMM_WORLD;
	
	MPI_Init(&argc, &argv);
	
	MPI_Comm_size(comm, &nproc);
	MPI_Comm_rank(comm, &myrank);
	
    switch (myrank)
    {
        case 0:
            local_sum = sum(n);
            printf("Process %d, I calculate sum of numbers, result is %d\n", myrank, local_sum);
            break;
        case 1:
            local_sum = sum2(n);
            printf("Process %d, I calculate sum of squares, result is %d\n", myrank, local_sum);
            break;
        case 2:
            local_sum = sum3(n);
            printf("Process %d, I calculate sum of cubes, result is %d\n", myrank, local_sum);
            break;
        case 3:
            local_sum2 = sumsin(n);
            printf("Process %d, I calculate sum of sines, result is %f\n", myrank, local_sum2);
            break;
        case 4:
            local_sum2 = sumcos(n);
            printf("Process %d, I calculate sum of cosines, result is %f\n", myrank, local_sum2);
            break;
        case 5:
            local_sum2 = sumsin2(n);
            printf("Process %d, I calculate sum of sines squares, result is %f\n", myrank, local_sum2);
            break;
        case 6:
            local_sum2 = sumcos2(n);
            printf("Process %d, I calculate sum of cosines squares, result is %f\n", myrank, local_sum2);
            break;
        default:
        printf("Process %d, I was free\n", myrank);
        break;
    };
	
	MPI_Finalize();
	return 0;
}

//body of the function sum of numbers
long sum(int k)
{
	long ls = 0;
	while(k > 0)ls += k--;
	return ls;
};

//body of the function sum of squares
long sum2(int k)
{
	long ls = 0;
	for(long i = 1; i <= k; i++)ls += pow(i, 2);
	return ls;
};

//body of the function sum of cubes
long sum3(int k)
{
	long ls = 0;
	for(long i = 1; i <= k; i++)ls += pow(i, 3);
	return ls;
};

//body of the function sum of sines
double sumsin(int k)
{
    double ls =0;
    for(long i = 1; i <= k; i++) ls += sin(i);
    return ls;
};

//body of the function sum of cosines
double sumcos(int k)
{
    double ls =0;
    for(long i = 1; i <= k; i++) ls += cos(i);
    return ls;
};

//body of the function sum of sines squares
double sumsin2(int k)
{
    double ls =0;
    for(long i = 1; i <= k; i++) ls += pow(sin(i), 2);
    return ls;
};

//body of the function sum of cosines squares
double sumcos2(int k)
{
    double ls =0;
    for(long i = 1; i <= k; i++) ls += pow(cos(i), 2);
    return ls;
};