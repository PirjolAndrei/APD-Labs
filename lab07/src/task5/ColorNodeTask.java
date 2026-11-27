package task5;

import java.util.LinkedList;
import java.util.List;
import java.util.concurrent.RecursiveTask;

public class ColorNodeTask extends RecursiveTask<Void> {
    private final int step;
    private final int[] colors;

    public ColorNodeTask(int step, int[] colors) {
        this.step = step;
        this.colors = colors;
    }

    @Override
    protected Void compute() {
        if (step == task2.Main.getN()) {
            printColors(colors);
            return null;
        }

        List<ColorNodeTask> subTasks = new LinkedList<>();

        for (int i = 0; i < task2.Main.getCOLORS(); i++) {
            int[] newColors = colors.clone();
            newColors[step] = i;

            if (verifyColors(newColors, step)) {
                ColorNodeTask colorNodeTask = new ColorNodeTask(step + 1, newColors);
                subTasks.add(colorNodeTask);
                colorNodeTask.fork();
            }
        }

        for (ColorNodeTask colorNodeTask : subTasks) {
            colorNodeTask.join();
        }

        return null;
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
