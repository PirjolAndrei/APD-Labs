package task4;

import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.RecursiveTask;

public class NodeTask extends RecursiveTask<Void> {
    private int[][] graph;
    private int destination;
    private ArrayList<Integer> partialPath;


    public NodeTask(int[][] graph, int destination, ArrayList<Integer> partialPath) {
        this.graph = graph;
        this.destination = destination;
        this.partialPath = partialPath;
    }

    @Override
    protected Void compute() {
        if (partialPath.getLast() == destination) {
            System.out.println(partialPath);
            return null;
        }

        int lastNodeInPath = partialPath.getLast();

        List<NodeTask> subTasks = new ArrayList<>();

        for (int[] edges : graph) {
            if (edges[0] == lastNodeInPath) {
                if (partialPath.contains(edges[1])) {
                    continue;
                }

                ArrayList<Integer> newPartialPath = new ArrayList<>(partialPath);
                newPartialPath.add(edges[1]);

                NodeTask nodeTask = new NodeTask(graph, destination, newPartialPath);
                subTasks.add(nodeTask);
                nodeTask.fork();
            }
        }

        for (NodeTask nodeTask : subTasks) {
            nodeTask.join();
        }

        return null;
    }
}
