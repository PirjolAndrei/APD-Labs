#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>

#define MASTER 0

int main (int argc, char *argv[])
{
    int procs, rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int value = rank;

    for (int step = 1; step < procs; step *= 2) {
        // TODO
        if (rank + step < procs) {
            MPI_Send(&value, 1, MPI_INT, rank + step, 0, MPI_COMM_WORLD);
        }

        if (rank - step >= 0) {
            int curr_sum;
            MPI_Recv(&curr_sum, 1, MPI_INT, rank - step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            value += curr_sum;
        }
    }

    printf("Process [%d] has result = %d\n", rank, value);

    MPI_Finalize();

}

