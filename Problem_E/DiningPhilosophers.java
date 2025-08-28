import java.util.concurrent.locks.ReentrantLock;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.Semaphore;

public class DiningPhilosophers implements DiningServer {
    private final Semaphore[] chopsticks;
    private final ReentrantLock lock;
    private final Condition[] conditions;
    private final int numPhilosophers = 5;

    public DiningPhilosophers() {
        chopsticks = new Semaphore[numPhilosophers];
        conditions = new Condition[numPhilosophers];
        lock = new ReentrantLock();
        for (int i = 0; i < numPhilosophers; i++) {
            chopsticks[i] = new Semaphore(1); // One chopstick per philosopher
            conditions[i] = lock.newCondition();
        }
    }

    @Override
    public void takeForks(int philosopherNumber) {
        lock.lock();
        try {
            int left = philosopherNumber;
            int right = (philosopherNumber + 1) % numPhilosophers;

            // Asymmetric rule: even philosophers take right first, odd take left first
            if (philosopherNumber % 2 == 0) {
                chopsticks[right].acquire();
                chopsticks[left].acquire();
            } else {
                chopsticks[left].acquire();
                chopsticks[right].acquire();
            }

            // Signal if someone was waiting
            conditions[philosopherNumber].signal();
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        } finally {
            lock.unlock();
        }
    }

    @Override
    public void returnForks(int philosopherNumber) {
        lock.lock();
        try {
            int left = philosopherNumber;
            int right = (philosopherNumber + 1) % numPhilosophers;

            // Release chopsticks
            chopsticks[left].release();
            chopsticks[right].release();

            // Signal waiting philosophers
            conditions[philosopherNumber].signal();
            conditions[right].signal();
        } finally {
            lock.unlock();
        }
    }

    // Philosopher thread logic (example usage)
    public static void main(String[] args) {
        DiningPhilosophers dp = new DiningPhilosophers();
        Thread[] philosophers = new Thread[5];

        for (int i = 0; i < 5; i++) {
            final int id = i;
            philosophers[i] = new Thread(() -> {
                while (true) {
                    System.out.println("Philosopher " + id + " is thinking");
                    try { Thread.sleep((long) (Math.random() * 1000)); } catch (InterruptedException e) {}
                    System.out.println("Philosopher " + id + " is hungry");
                    dp.takeForks(id);
                    System.out.println("Philosopher " + id + " is eating");
                    try { Thread.sleep((long) (Math.random() * 1000)); } catch (InterruptedException e) {}
                    dp.returnForks(id);
                }
            });
            philosophers[i].start();
        }
    }
}