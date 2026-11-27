package task1;

import java.util.ArrayList;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.atomic.AtomicInteger;

public class NodeRunnable implements Runnable {
    private ArrayList<Integer> partialPath;
    private int destination;
    private int[][] graph;
    private ExecutorService executor;
    private AtomicInteger inQueue;

    public NodeRunnable(ArrayList<Integer> partialPath, int destination, int[][] graph,
                        ExecutorService executor, AtomicInteger inQueue) {
        this.partialPath = partialPath;
        this.destination = destination;
        this.graph = graph;
        this.executor = executor;
        this.inQueue = inQueue;
    }

    @Override
    public void run() {
        try {
            if (partialPath.getLast() == destination) {
                System.out.println(partialPath);
                return;
            }

            int lastNodeInPath = partialPath.getLast();
            for (int[] edges : graph) {
                if (edges[0] == lastNodeInPath) {
                    if (partialPath.contains(edges[1])) {
                        continue;
                    }

                    ArrayList<Integer> newPartialPath = new ArrayList<>(partialPath);

                    newPartialPath.add(edges[1]);

                    inQueue.incrementAndGet();
                    executor.submit(new NodeRunnable(newPartialPath, destination, graph, executor, inQueue));
                }
            }
        } finally {
            inQueue.decrementAndGet();

            if (inQueue.get() == 0) {
                executor.shutdown();
            }
        }
    }
}
