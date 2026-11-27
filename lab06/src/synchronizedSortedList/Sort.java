package synchronizedSortedList;

import java.util.Collections;
import java.util.List;
import java.util.concurrent.Semaphore;

public class Sort extends Thread {
    private final List<Integer> list;
    private final Semaphore readersFinished;
    private final int numberOfReaders;

    public Sort(List<Integer> list, Semaphore readersFinished, int numberOfReaders) {
        super();
        this.list = list;
        this.readersFinished = readersFinished;
        this.numberOfReaders = numberOfReaders;
    }

    @Override
    public void run() {
        try {
            readersFinished.acquire(numberOfReaders);

            Collections.sort(list);
        } catch (InterruptedException e) {
            e.printStackTrace();
        }
    }
}
