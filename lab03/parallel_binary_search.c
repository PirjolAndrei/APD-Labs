#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <stdbool.h>

#define INSIDE -1 // daca numarul cautat este in interiorul intervalului
#define OUTSIDE -2 // daca numarul cautat este in afara intervalului

pthread_barrier_t *barrier;

struct my_arg {
	int id;
	int N;
	int P;
	int number;
	int *left;
	int *right;
	int *keep_running;
	int *v;
	int *found;
};

/*
void binary_search() {
	while (keep_running) {
		int mid = left + (right - left) / 2;
		if (left > right) {
			printf("Number not found\n");
			break;
		}

		if (v[mid] == number) {
			keep_running = 0;
			printf("Number found at position %d\n", mid);
		} else if (v[mid] > number) {
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
}
*/

void *f(void *arg)
{
	struct my_arg* data = (struct my_arg*) arg;

	while (*data->keep_running) {
		int size = *data->right - *data->left;

		// TODO: implementati parallel binary search

		int start = *data->left + data->id * size / data->P;
		int end = *data->left + (data->id + 1) * size / data->P;

		if (start < end && data->v[start] <= data->number && data->number <= data->v[end - 1]) {
			data->found[data->id] = INSIDE;

			if (data->v[start] == data->number) {
				data->found[data->id] = start;
			} else if (data->v[end - 1] == data->number) {
				data->found[data->id] = end - 1;
			}
		} else {
			data->found[data->id] = OUTSIDE;
		}

		pthread_barrier_wait(barrier);

		if (data->id == 0) {
			int found_id = -1;
			bool found_number = false;

			for (int i = 0; i < data->P; i++) {
				if (data->found[i] != OUTSIDE && data->found[i] != INSIDE) {
					*data->keep_running = 0;
					found_number = true;

					printf("Found number %d at position %d\n", data->number, data->found[i]);
				} else if (data->found[i] == INSIDE) {
					found_id = i;
				}
			}

			if (found_id != -1) {
				int old_left = *data->left;
				int old_size = *data->right - *data->left;

				*data->left = old_left + data->id * old_size / data->P;
				*data->right = old_left + data->id * old_size / data->P;
			} else if (found_id == -1 && found_number == false) {
				printf("Number %d is not in the array\n", data->number);

				*data->keep_running = 0;
			}
		}

		pthread_barrier_wait(barrier);

	}

	pthread_exit(NULL);
}

void display_vector(int *v, int size) {
	int i;

	for (i = 0; i < size; i++) {
		printf("%d ", v[i]);
	}

	printf("\n");
}


int main(int argc, char *argv[])
{
	int r, N, P, number, keep_running, left, right;
	int *v;
	int *found;
	void *status;
	pthread_t *threads;
	struct my_arg *arguments;

	if (argc < 4) {
		printf("Usage:\n\t./ex N P number\n");
		return 1;
	}

	N = atoi(argv[1]);
	P = atoi(argv[2]);
	number = atoi(argv[3]);

	barrier = malloc(sizeof(pthread_barrier_t));
	pthread_barrier_init(barrier, NULL, P);

	keep_running = 1;
	left = 0;
	right = N;

	v = (int*) malloc(N * sizeof(int));
	threads = (pthread_t*) malloc(P * sizeof(pthread_t));
	arguments = (struct my_arg*) malloc(P * sizeof(struct my_arg));
	found = (int*) malloc(P * sizeof(int));

	for (int i = 0; i < N; i++) {
		v[i] = i * 2;
	}

	display_vector(v, N);

	for (int i = 0; i < P; i++) {
		arguments[i].id = i;
		arguments[i].N = N;
		arguments[i].P = P;
		arguments[i].number = number;
		arguments[i].left = &left;
		arguments[i].right = &right;
		arguments[i].keep_running = &keep_running;
		arguments[i].v = v;
		arguments[i].found = found;

		r = pthread_create(&threads[i], NULL, f, &arguments[i]);

		if (r) {
			printf("Eroare la crearea thread-ului %d\n", i);
			exit(-1);
		}
	}

	for (int i = 0; i < P; i++) {
		r = pthread_join(threads[i], &status);

		if (r) {
			printf("Eroare la asteptarea thread-ului %d\n", i);
			exit(-1);
		}
	}

	free(v);
	free(threads);
	free(arguments);

	pthread_barrier_destroy(barrier);
	free(barrier);

	return 0;
}
