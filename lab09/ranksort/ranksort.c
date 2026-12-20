#include<mpi.h>
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define N 1000
#define MASTER 0

void compareVectors(int * a, int * b) {
	// DO NOT MODIFY
	int i;
	for(i = 0; i < N; i++) {
		if(a[i]!=b[i]) {
			printf("Sorted incorrectly\n");
			return;
		}
	}
	printf("Sorted correctly\n");
}

void displayVector(int * v) {
	// DO NOT MODIFY
	int i;
	int displayWidth = 2 + log10(v[N-1]);
	for(i = 0; i < N; i++) {
		printf("%*i", displayWidth, v[i]);
	}
	printf("\n");
}

int cmp(const void *a, const void *b) {
	// DO NOT MODIFY
	int A = *(int*)a;
	int B = *(int*)b;
	return A-B;
}
 
int main(int argc, char * argv[]) {
	int rank, i, j;
	int nProcesses;
	MPI_Init(&argc, &argv);
	int pos[N];
	int *v = (int*)malloc(sizeof(int)*N);
	int *vQSort = (int*)malloc(sizeof(int)*N);
	int *sorted = malloc(sizeof(int) * N);

	for (i = 0; i < N; i++)
		pos[i] = 0;

	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &nProcesses);
	printf("Hello from %i/%i\n", rank, nProcesses);

    if (rank == MASTER) {
        // generate random vector

        srandom(42);

        for (i = 0; i < N; i++) {
            v[i] = random() % N + 1;
        }
    }

    // send the vector to all processes
	MPI_Bcast(v, N, MPI_INT, MASTER, MPI_COMM_WORLD);

	int start = rank * N / nProcesses;
    int end = (rank + 1) * N / nProcesses;

    for (i = start; i < end; i++) {
        pos[i] = 0;

        for (j = 0; j < N; j++) {

            if (v[i] > v[j] || (v[i] == v[j] && j < i)) {
                pos[i]++;
            }
        }
    }

	if(rank == 0) {
		// DO NOT MODIFY
		displayVector(v);

		// make copy to check it against qsort
		// DO NOT MODIFY
		for(i = 0; i < N; i++)
			vQSort[i] = v[i];
		qsort(vQSort, N, sizeof(int), cmp);

		// sort the vector v
        // recv the new pozitions
		for (i = 1; i < nProcesses; i++) {
            int recv_start = i * N / nProcesses;
            int recv_end = (i + 1) * N / nProcesses;

            MPI_Recv(&pos[recv_start], recv_end - recv_start, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        for (i = 0; i < N; i++) {
            sorted[pos[i]] = v[i];
        }

        for (i = 0; i < N; i++) {
            v[i] = sorted[i];
        }

		displayVector(v);
		compareVectors(v, vQSort);
	} else {
		
        // compute the positions
        // send the new positions to process MASTER

		MPI_Send(&pos[start], end - start, MPI_INT, MASTER, 0,MPI_COMM_WORLD);
	}

	MPI_Finalize();
	return 0;
}
