#include <iostream>
#include <string>
using namespace std;

#define MAX 10

struct Cargo {
    string id;
    string priority; // "Urgent" or "Standard"
    int weight;
};

// Queue (FIFO) - Incoming Cargo Pods
class CargoQueue {
    Cargo arr[MAX];
    int front, rear;
public:
    CargoQueue() { front = -1; rear = -1; }
    bool isEmpty() { return front == -1 || front > rear; }
    bool isFull() { return rear == MAX - 1; }

    void enqueue(Cargo c) {
        if (isFull()) { cout << "Launch Queue is Full!\n"; return; }
        if (front == -1) front = 0;
        arr[++rear] = c;
    }

    Cargo dequeue() {
        Cargo empty = {"", "", 0};
        if (isEmpty()) return empty;
        Cargo c = arr[front++];
        if (front > rear) front = rear = -1;
        return c;
    }

    void display() {
        cout << "Launch Queue (Front -> Rear): ";
        if (isEmpty()) { cout << "EMPTY\n"; return; }
        for (int i = front; i <= rear; i++)
            cout << "[" << arr[i].id << ":" << arr[i].priority << "] ";
        cout << "\n";
    }
};

// Stack (LIFO) - Emergency Holding Bay
class HoldingStack {
    Cargo arr[MAX];
    int top;
public:
    HoldingStack() { top = -1; }
    bool isEmpty() { return top == -1; }
    bool isFull() { return top == MAX - 1; }

    void push(Cargo c) {
        if (isFull()) { cout << "Holding Bay Full!\n"; return; }
        arr[++top] = c;
    }

    Cargo pop() {
        Cargo empty = {"", "", 0};
        if (isEmpty()) return empty;
        return arr[top--];
    }

    void display() {
        cout << "Holding Stack (LIFO): ";
        if (isEmpty()) { cout << "EMPTY\n"; return; }
        for (int i = top; i >= 0; i--)
            cout << "[" << arr[i].id << ":" << arr[i].priority << "] ";
        cout << "\n";
    }
};

int main() {
    CargoQueue q;
    HoldingStack s;
    int fuel = 100, delivered = 0, choice;

    q.enqueue({"C1", "Standard", 10});
    q.enqueue({"C2", "Urgent", 25});
    q.enqueue({"C3", "Standard", 15});
    q.enqueue({"C4", "Urgent", 20});

    while (true) {
        cout << "\n=== SPACE CARGO RESCUE MISSION ===\n";
        cout << "Shuttle Fuel: " << fuel << "% | Pods Delivered: " << delivered << "\n";
        q.display();
        s.display();
        cout << "\n1. Launch Cargo Pod (Dequeue Front)\n";
        cout << "2. Hold Front Pod in Bay (Push to Stack)\n";
        cout << "3. Return Pod from Bay to Queue (Pop & Enqueue)\n";
        cout << "4. Add New Cargo Pod\n";
        cout << "5. Exit\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (q.isEmpty()) { cout << "No cargo pods in queue!\n"; continue; }
            Cargo c = q.dequeue();
            fuel -= c.weight;
            delivered++;
            if (fuel <= 0) {
                cout << "Fuel depleted while launching " << c.id << "! MISSION FAILED!\n";
                break;
            }
            cout << c.id << " (" << c.priority << ") launched! Fuel remaining: " << fuel << "%.\n";
        } else if (choice == 2) {
            if (q.isEmpty() || s.isFull()) { cout << "Cannot move pod to holding bay!\n"; continue; }
            Cargo c = q.dequeue();
            s.push(c);
            cout << c.id << " moved to Holding Stack.\n";
        } else if (choice == 3) {
            if (s.isEmpty() || q.isFull()) { cout << "Cannot return pod from holding bay!\n"; continue; }
            Cargo c = s.pop();
            q.enqueue(c);
            cout << c.id << " returned to Launch Queue.\n";
        } else if (choice == 4) {
            if (q.isFull()) { cout << "Queue is Full!\n"; continue; }
            Cargo c;
            cout << "Enter Pod ID (e.g., C5): "; cin >> c.id;
            cout << "Enter Priority (Urgent/Standard): "; cin >> c.priority;
            c.weight = (c.priority == "Urgent") ? 20 : 10;
            q.enqueue(c);
        } else if (choice == 5) {
            break;
        }
    }
    return 0;
}
