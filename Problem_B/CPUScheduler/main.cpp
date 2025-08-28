#include <iostream>
#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Process structure
struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int priority;
    int remainingTime;
    int waitTime;
    int turnaroundTime;
};

// Queue for multilevel structure
class SchedulerQueue {
public:
    queue<Process> q;
    string algorithm;
    int timeQuantum;

    SchedulerQueue(string alg, int quantum = 0) : algorithm(alg), timeQuantum(quantum) {}
};

// Multilevel CPU Scheduler
class CPUScheduler {
private:
    vector<SchedulerQueue> queues;
    int currentTime;
    bool isPreemptive;

public:
    CPUScheduler() {
        // Initialize three queues
        queues.push_back(SchedulerQueue("Round Robin", 2));  // High priority
        queues.push_back(SchedulerQueue("Priority", 0));     // Medium priority
        queues.push_back(SchedulerQueue("FIFO", 0));         // Low priority
        currentTime = 0;
        isPreemptive = true;
        srand(time(0));  // Seed for random numbers
    }

    void addProcess(int id, int arrival, int burst, int priority) {
        Process p = {id, arrival, burst, priority, burst, 0, 0};
        int queueIndex = min(2, max(0, 2 - priority / 10)); // Map priority to queue (0 = high, 2 = low)
        queues[queueIndex].q.push(p);
    }

    void simulate() {
        vector<Process> completed;
        while (true) {
            bool allEmpty = true;
            for (auto& q : queues) if (!q.q.empty()) allEmpty = false;

            if (allEmpty) break;

            for (int i = 0; i < queues.size(); i++) {
                auto& q = queues[i];
                if (q.q.empty()) continue;

                Process p = q.q.front();
                q.q.pop();

                if (currentTime < p.arrivalTime) currentTime = p.arrivalTime;

                int executeTime = (q.algorithm == "Round Robin") ? min(q.timeQuantum, p.remainingTime) : p.remainingTime;
                if (isPreemptive && i > 0) { // Check for preemption from higher queue
                    for (int j = 0; j < i; j++) if (!queues[j].q.empty()) {
                        executeTime = min(executeTime, 1); // Preempt with minimal time
                        break;
                    }
                }

                currentTime += executeTime;
                p.remainingTime -= executeTime;
                p.waitTime = currentTime - p.arrivalTime - p.burstTime + p.remainingTime;

                if (p.remainingTime <= 0) {
                    p.turnaroundTime = currentTime - p.arrivalTime;
                    completed.push_back(p);
                } else {
                    q.q.push(p); // Return to queue if not finished
                }

                // Move to higher queue if priority increases (simplified)
                if (p.remainingTime > 0 && rand() % 10 == 0) {
                    p.priority -= 10; // Increase priority
                    int newQueue = min(2, max(0, 2 - p.priority / 10));
                    if (newQueue < i) queues[newQueue].q.push(p);
                }
            }
        }

        // Calculate and display metrics
        float cpuUtil = 0, throughput = 0, avgTurnaround = 0, avgWait = 0;
        if (!completed.empty()) {
            cpuUtil = 100.0 * currentTime / (currentTime + 1); // Simplified
            throughput = completed.size() / (float)currentTime;
            for (auto& p : completed) {
                avgTurnaround += p.turnaroundTime;
                avgWait += p.waitTime;
            }
            avgTurnaround /= completed.size();
            avgWait /= completed.size();
        }

        cout << "Simulation Metrics:\n";
        cout << "CPU Utilization: " << cpuUtil << "%\n";
        cout << "Throughput: " << throughput << " processes/unit time\n";
        cout << "Average Turnaround Time: " << avgTurnaround << " units\n";
        cout << "Average Waiting Time: " << avgWait << " units\n";
    }
};

int main() {
    CPUScheduler scheduler;
    // Add sample processes (id, arrival, burst, priority)
    scheduler.addProcess(1, 0, 5, 20);  // Low priority
    scheduler.addProcess(2, 1, 3, 10);  // Medium priority
    scheduler.addProcess(3, 2, 4, 0);   // High priority
    scheduler.simulate();
    return 0;
}