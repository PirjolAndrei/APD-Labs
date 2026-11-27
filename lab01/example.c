#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 2 //sysconf(_SC_NPROCESSORS_CONF)

void *f(void *arg) {
  long id = *(long *)arg;

  for (int i = 0; i < 100; i++) {
    printf("Hello World din thread-ul %ld si id-ul iteratiei %d\n", id, i);
  }

  pthread_exit(NULL);
}

void *first_thread(void *arg) {
  long id = *(long *)arg;

  printf("Functia pentru primul thread\n");

  pthread_exit(NULL);
}

void *second_thread(void *arg) {
  long id = *(long *)arg;

  printf("Functia pentru al doilea threaad\n");

  pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
  pthread_t threads[NUM_THREADS];
  int r;
  long id;
  void *status;
  long ids[NUM_THREADS];

  for (id = 0; id < NUM_THREADS; id++) {
    ids[id] = id;

    if (id == 0) {
      r = pthread_create(&threads[id], NULL, first_thread, &ids[id]);
    } else if (id == 1) {
      r = pthread_create(&threads[id], NULL, second_thread, &ids[id]);
    }

    if (r) {
      printf("Eroare la crearea thread-ului %ld\n", id);
      exit(-1);
    }
  }

  for (id = 0; id < NUM_THREADS; id++) {
    r = pthread_join(threads[id], &status);

    if (r) {
      printf("Eroare la asteptarea thread-ului %ld\n", id);
      exit(-1);
    }
  }

  return 0;
}
