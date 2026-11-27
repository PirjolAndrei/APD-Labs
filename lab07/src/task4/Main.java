package task4;

import sampleForkJoinPool.Task;

import java.util.ArrayList;
import java.util.concurrent.ForkJoinPool;

public class Main {
    static int[][] graph = { { 0, 1 }, { 0, 4 }, { 0, 5 }, { 1, 0 }, { 1, 2 }, { 1, 6 }, { 2, 1 }, { 2, 3 }, { 2, 7 },
            { 3, 2 }, { 3, 4 }, { 3, 8 }, { 4, 0 }, { 4, 3 }, { 4, 9 }, { 5, 0 }, { 5, 7 }, { 5, 8 }, { 6, 1 },
            { 6, 8 }, { 6, 9 }, { 7, 2 }, { 7, 5 }, { 7, 9 }, { 8, 3 }, { 8, 5 }, { 8, 6 }, { 9, 4 }, { 9, 6 },
            { 9, 7 } };

    public static void main(String[] args) {
        int destination = 3;
        ArrayList<Integer> partialPath = new ArrayList<>();
        partialPath.add(0);

        ForkJoinPool pool = new ForkJoinPool(24);
        pool.invoke(new NodeTask(graph, destination, partialPath));
        pool.shutdown();
    }
}
