package synchronizedSortedList;

import java.io.File;
import java.io.FileNotFoundException;
import java.util.List;
import java.util.Scanner;
import java.util.concurrent.Semaphore;

public class Reader extends Thread {
    private final String filename;
    private final List<Integer> list;

    private final Semaphore listMutex;
    private final Semaphore readersFinished;

    public Reader(String filename, List<Integer> list, Semaphore listMutex, Semaphore readersFinished) {
        this.filename = filename;
        this.list = list;
        this.listMutex = listMutex;
        this.readersFinished = readersFinished;
    }

    @Override
    public void run() {
        try {
            Scanner scanner = new Scanner(new File(filename));
            while (scanner.hasNextInt()) {
                int number = scanner.nextInt();

                listMutex.acquire();

                list.add(number);

                listMutex.release();
            }
        } catch (FileNotFoundException e) {
            e.printStackTrace();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        } finally {
            readersFinished.release();
        }
    }
}
