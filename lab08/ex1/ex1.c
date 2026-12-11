#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main (int argc, char *argv[])
{
    int  numtasks, rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);

    int number_to_send;
    srand(time(NULL));

    // First process starts the circle.
    if (rank == 0) {
        // First process starts the circle.
        // Generate a random number.
        // Send the number to the next process.
        number_to_send = rand() % 1000;
        printf("%d\n", number_to_send);
    
        MPI_Send(&number_to_send, 1, MPI_INT, rank + 1, 0, MPI_COMM_WORLD);

        MPI_Recv(&number_to_send, 1, MPI_INT, numtasks - 1, 0, MPI_COMM_WORLD, NULL);
        
        printf("%d\n", number_to_send);
    } else if (rank == numtasks - 1) {
        // Last process close the circle.
        // Receives the number from the previous process.
        // Increments the number.
        // Sends the number to the first process.
        MPI_Recv(&number_to_send, 1, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, NULL);

        number_to_send += 2;

        MPI_Send(&number_to_send, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    } else {
        // Middle process.
        // Receives the number from the previous process.
        // Increments the number.
        // Sends the number to the next process.
        MPI_Recv(&number_to_send, 1, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, NULL);

        number_to_send += 2;

        MPI_Send(&number_to_send, 1, MPI_INT, rank + 1, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
}

