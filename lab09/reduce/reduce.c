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

    for (int step = 2; step <= procs; step *= 2) {
        // TODO

        if (rank % step == 0) {
            int curr_sum;
            MPI_Recv(&curr_sum, 1, MPI_INT, rank + (step / 2), 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            value += curr_sum;
        } else if (rank % (step / 2) == 0) {
            MPI_Send(&value, 1, MPI_INT, rank - (step / 2), 0, MPI_COMM_WORLD);
        }
    }

    if (rank == MASTER) {
        printf("Result = %d\n", value);
    }

    MPI_Finalize();

    return 0;
}

