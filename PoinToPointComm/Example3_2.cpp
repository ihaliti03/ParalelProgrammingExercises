/*
   Write a program that computes the integral of the function f by use of trapozoidal rule. 
   Integration interval is [a, b].
   Each procees should compute a part of the integral, and the local
   results will be collected to the global result. 
   Read of data are defined through a function, 
   final results also will be accumulated into a function.
             
    Date. 30.03.2025
    Author. J. Ajdari
*/
#include <iostream>
#include <mpi.h>

using namespace std;

main(int argc, char *argv[])
{
	int nbproc, myrank, n, local_n;
	float a, b, h, local_a, local_b, integral, total;
	MPI_Status status;
    MPI_Comm comm = MPI_COMM_WORLD;

	//prototype declarations
	void getdata(float& , float& , int& , int , int );
	float trapez(float , float , int , float );

	MPI_Init(&argc, &argv);
	MPI_Comm_size(comm, &nbproc);
	MPI_Comm_rank(comm, &myrank);

	// Read of the input data
	// a and b are the border of the integration (integral), 
	getdata(a, b, n, myrank, nbproc);

	h = ( b - a ) / n;    // h integration step, the same for each process
	local_n = n / nbproc;  // the number of integration points, local points

	local_a = a + myrank * local_n  * h;//determine the left border
	local_b = local_a + local_n * h;//determine the right border

	integral = trapez(local_a, local_b, local_n, h);

	//sending the local computed results
	if (myrank == 0) 
	{
    	total = integral;
    	for (int i = 1; i < nbproc; i++) 
		{
    		//receiving the partial results
    		MPI_Recv(&integral, 1, MPI_FLOAT, i, 0, comm, &status);
       	 	total = total + integral;
    	}
	}
	else
	{ 
   		//sending partial results
     	MPI_Send(&integral, 1, MPI_FLOAT, 0, 0, comm);
	}

	// printing the results
	if (myrank == 0) 
	{
    	cout<<"With n = "<< n<<" trapezes, the value of the integral, from ";
   		cout<<a<<" to "<<b<<" is "<<total<<endl;
	}

 	MPI_Finalize();
}


//Read of input data
void getdata(float& aptr, float& bptr, int& nptr, int my_rank, int nb_p) 
{

    int source = 0;
    int dest;
    int tag;
    MPI_Status stat;
    MPI_Comm com = MPI_COMM_WORLD;

    if (my_rank == 0)
    {
        cout<<"Input a, b, and n"<<endl;
        cout<<"a= ";cin>>aptr;//left border
        cout<<"b= ";cin>>bptr;//right border
        cout<<"n= ";cin>>nptr;//number of points
        for (dest = 1; dest < nb_p; dest++)
        {
            tag = 0;
            MPI_Send(&aptr, 1, MPI_FLOAT, dest, tag, com);
            tag = 1;
            MPI_Send(&bptr, 1, MPI_FLOAT, dest, tag, com);
            tag = 2;
            MPI_Send(&nptr, 1, MPI_INT, dest, tag, com);
        }
    } 
    else 
    {
        tag = 0;
        MPI_Recv(&aptr, 1, MPI_FLOAT, source, tag, com, &stat);
        tag = 1;
        MPI_Recv(&bptr, 1, MPI_FLOAT, source, tag, com, &stat);
        tag = 2;
        MPI_Recv(&nptr, 1, MPI_INT, source, tag, com, &stat);
    }
}


float trapez(float local_a, float local_b, int local_n, float h)
{

    float integral;
    float x;
    int i;

    float f(float x); // function which should be integrate

    integral = (f(local_a) + f(local_b))/2.0;
    x = local_a;
    for (i = 1; i < local_n; i++) 
    {
        x = x + h;
        integral = integral + f(x);
    }
    integral = integral*h;
    return integral;
} //  Trapez



float f(float x) 
{
    float return_val;
    return_val = x*x;
    return return_val;
} // f
