#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOT 0

int main (int argc, char *argv[])
{
    int  numtasks, rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);

    // Checks the number of processes allowed.
    if (numtasks != 2) {
        printf("Wrong number of processes. Only 2 allowed!\n");
        MPI_Finalize();
        return 0;
    }

    // How many numbers will be sent.
    int send_numbers = 10;

    srand(time(NULL));

    int random_value, random_tag;

    if (rank == 0) {
        // Generate the random numbers.
        // Generate the random tags.
        // Sends the numbers with the tags to the second process.

        for (int i = 0; i < send_numbers; i++) {
            random_value = rand() % 1000;

            random_tag = rand() % 10;

            MPI_Send(&random_value, 1, MPI_INT, 1, random_tag, MPI_COMM_WORLD);
        }
    } else {

        // Receives the information from the first process.
        // Prints the numbers with their corresponding tags.
        MPI_Status status;
        MPI_Recv(&random_value, 1, MPI_INT, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

        printf("Process 1 received value [%d] and tag [%d]\n", random_value, status.MPI_TAG);
    }

    MPI_Finalize();

}

