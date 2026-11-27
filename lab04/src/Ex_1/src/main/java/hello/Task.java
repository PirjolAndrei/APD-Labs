package hello;

public class Task extends Thread {
    private int id;
    private String helloMessage;

    public Task(int id) {
        this.id = id;
    }

    public void run() {
        helloMessage = "Hello from thread " + id;
    }

    public String getResult() {
        return helloMessage;
    }

}