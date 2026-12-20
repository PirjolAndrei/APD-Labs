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

    int value;

    if (rank == MASTER) {
        value = 7;
    }

    for (int step = 1; step < procs; step *= 2) {
        // TODO

        if (rank < step && rank + step < procs) {
            MPI_Send(&value, 1, MPI_INT, rank + step, 0, MPI_COMM_WORLD);
        } else if (rank >= step && rank < step * 2) {
            MPI_Recv(&value, 1, MPI_INT, rank - step, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }

    printf("Process [%d] has value = %d\n", rank, value);

    MPI_Finalize();

}

