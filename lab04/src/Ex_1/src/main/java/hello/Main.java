package hello;

public class Main {
    public static void main(String[] args) {
        int NUMBER_OF_THREADS = Runtime.getRuntime().availableProcessors();
        Thread[] threads = new Thread[NUMBER_OF_THREADS];

        for (int i = 0; i < NUMBER_OF_THREADS; i++) {
            threads[i] = new Task(i);
            threads[i].start();
        }

        for (int i = 0; i < NUMBER_OF_THREADS; i++) {
            try {
                threads[i].join();
                System.out.println(((Task)threads[i]).getResult());
            } catch (InterruptedException e) {
                e.printStackTrace();
            }
        }
    }
}
