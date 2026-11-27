package task2;

import java.util.concurrent.ExecutorService;
import java.util.concurrent.atomic.AtomicInteger;

public class ColorNodesRunnable implements Runnable {
    private final int step;
    private final int[] colors;
    private final ExecutorService executor;
    private final AtomicInteger inQueue;

    public ColorNodesRunnable(int step, int[] colors, ExecutorService executor, AtomicInteger inQueue) {
        this.step = step;
        this.colors = colors;
        this.executor = executor;
        this.inQueue = inQueue;
    }

    @Override
    public void run() {
        try {
            if (step == Main.getN()) {
                printColors(colors);
                return;
            }

            for (int i = 0; i < Main.getCOLORS(); i++) {
                int[] newColors = colors.clone();
                newColors[step] = i;

                if (verifyColors(newColors, step)) {
                    inQueue.incrementAndGet();
                    executor.submit(new ColorNodesRunnable(step + 1, newColors, executor, inQueue));
                }
            }
        } finally {
            inQueue.decrementAndGet();

            if (inQueue.get() == 0) {
                executor.shutdown();
            }
        }
    }

    private static boolean verifyColors(int[] colors, int step) {
        for (int i = 0; i < step; i++) {
            if (colors[i] == colors[step] && isEdge(i, step)) {
                return false;
            }
        }

        return true;
    }

    private static boolean isEdge(int a, int b) {
        for (int[] edges : Main.getGraph()) {
            if (edges[0] == a && edges[1] == b) {
                return true;
            }
        }

        return false;
    }

    static void printColors(int[] colors) {
        StringBuilder aux = new StringBuilder();

        for (int color : colors) {
            aux.append(color).append(" ");
        }

        System.out.println(aux);
    }
}
