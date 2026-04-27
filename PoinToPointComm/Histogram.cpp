/*
Histogram example from lecture, implemented in C++

*/

#include <iostream>
#include <ctime>

using namespace std;

void readnumbers(long, double*);
double extmeas(bool, long, double*);
double minmax(bool, double, double);
void printnumbers(long, double*);
void printnumbers(long, long*);


int main(int argc, char ** argv)
{
	int data_count = atol(argv[1]), bin_count = atol(argv[2]), i, j;
	double *data = (double*)malloc(data_count * sizeof(double));
	double *bin_maxes  = (double*)malloc((bin_count + 1) * sizeof(double));
	long *bin_counts  = (long*)malloc(bin_count * sizeof(long));
	double min_meas, max_meas, bin_width;
	
	readnumbers(data_count, data);
	#ifdef DEBUG
	   printnumbers(data_count, data);
	#endif
	min_meas = extmeas(false, data_count, data);
	max_meas = extmeas(true, data_count, data);
	bin_width = (max_meas - min_meas) / bin_count;
	for (i = 0; i < bin_count; i++)
	{
  	  bin_maxes[i] = min_meas + bin_width * i;
	  bin_counts[i] = 0;
	};
	bin_maxes[bin_count] = max_meas;
    i= 0;
	while(i < data_count)
	{
		for(j = 1; j < bin_count + 1; j++)
			if((data[i] >= bin_maxes[j - 1]) and (data[i] <= bin_maxes[j]))
			{
				bin_counts[j - 1]++;
				break;
			}
		
		i++	;	 
	}
	#ifdef DEBUG
	  printnumbers(bin_count + 1, bin_maxes);
	  printnumbers(bin_count, bin_counts);
	  printf("\n\n");
	#endif
	for (i = 1; i < bin_count + 1; i++)
	{ 
		printf("%5.2f\t%5.2f\t\t%d\n", bin_maxes[i-1], bin_maxes[i], bin_counts[i-1]);
	}
		
	free(data); free(bin_maxes); free(bin_counts);
	return 0;
};

void readnumbers(long n, double *a)
{
	long i;
	srand(time(nullptr));
	for(i = 0; i < n; i++)
		a[i] = (rand() % 10000) / 100.0;
};

double extmeas(bool p, long n, double *a)
{
	double res = a[0];
	for(long i = 1; i < n; i++) res = minmax(p,res, a[i]);
	return res;
};

double minmax(bool p,double x, double y)
{
	double res = x;
	if (p)
	{
		if(res < y)res = y;
	}
	else
	{
		if(res > y)res = y;
	}
	return res;
};

void printnumbers(long n, long *a)
{
	long i;
	printf("\n");
	for(i = 0; i < n; i++)printf("%d\t", a[i]);
	printf("\n");	
};

void printnumbers(long n, double *a)
{
	long i;
	printf("\n");
	for(i = 0; i < n; i++)printf("%5.2f\t", a[i]);
	printf("\n");	
};
