package shortestPathsFloyd_Warshall;

import java.util.concurrent.BrokenBarrierException;

public class MyThread extends Thread {
    private int id;
    private int[][] graph;
    private int N;
    private int P;

    public MyThread(int id, int[][] graph, int N, int P) {
        this.id = id;
        this.graph = graph;
        this.N = N;
        this.P = P;
    }

    @Override
    public void run() {
        int start = id * N / P;
        int end = Math.min((id + 1) * N / P, N);

        for (int k = 0; k < N; k++) {
            for (int i = start; i < end; i++) {
                for (int j = 0; j < N; j++) {
                    graph[i][j] = Math.min(graph[i][k] + graph[k][j], graph[i][j]);
                }
            }

            try {
                Main.barrier.await();
            } catch (BrokenBarrierException | InterruptedException e) {
                e.printStackTrace();
            }
        }
    }
}
