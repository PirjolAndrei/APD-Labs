package doubleVectorElements;

public class MyThread extends Thread {
    private int id;
    private int N;
    private int P;
    private int[] v;

    public MyThread(int id, int N, int P, int[] v) {
        this.id = id;
        this.N = N;
        this.P = P;
        this.v = v;
    }

    public void run() {
        int start = id * N / P;
        int end = Math.min((id + 1) * N / P, N);
        for (int i = start; i < end; i++) {
            v[i] = 2 * v[i];
        }
    }
}
