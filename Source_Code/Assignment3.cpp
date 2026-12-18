// Assignment 3 - Ride-Hailing Dispatch System
// Student: Sufiyan Raza | Roll No: F24-0686

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// Record structure for Ride-Hailing Dispatch System
struct RideRecord {
    string id;
    string passengerName;
    string routeDetails;
    int priority; // 1 = Highest, 2 = Medium, 3 = Normal
};

// Display mandatory identification banner with system date & time
void printBanner() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char dateBuf[20], timeBuf[20];
    strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d", ltm);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", ltm);

    cout << "========================================================\n";
    cout << "            DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                     ASSIGNMENT 3\n\n";
    cout << "Student Name : Sufiyan Raza\n";
    cout << "Roll Number  : F24-0686\n";
    cout << "Date         : " << dateBuf << "\n";
    cout << "Time         : " << timeBuf << "\n";
    cout << "System       : Ride-Hailing Dispatch System (U = 6)\n";
    cout << "========================================================\n\n";
}

void printRecord(const RideRecord& r) {
    cout << "[" << r.id << " | " << r.passengerName
         << " | " << r.routeDetails << " | P" << r.priority << "]";
}

// ============================================================
// PART 1: QUEUE USING A SINGLY LINKED LIST (FIFO)
// ============================================================
struct QNode {
    RideRecord data;
    QNode* next;
};

class LinkedQueue {
private:
    QNode* frontPtr;
    QNode* rearPtr;
    int count;

public:
    LinkedQueue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}

    bool isEmpty() {
        return frontPtr == nullptr;
    }

    int size() {
        return count;
    }

    void enqueue(RideRecord rec) {
        QNode* newNode = new QNode{rec, nullptr};
        if (isEmpty()) {
            frontPtr = rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
        count++;
    }

    bool dequeue(RideRecord& removed) {
        if (isEmpty()) {
            cout << "Queue Underflow! Cannot dequeue from an empty queue.\n";
            return false;
        }
        QNode* temp = frontPtr;
        removed = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) {
            rearPtr = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    RideRecord front() {
        return frontPtr->data;
    }

    RideRecord rear() {
        return rearPtr->data;
    }

    void display() {
        if (isEmpty()) {
            cout << "  (Queue is empty)\n";
            return;
        }
        QNode* curr = frontPtr;
        int i = 1;
        while (curr != nullptr) {
            cout << "  " << i++ << ". ";
            printRecord(curr->data);
            cout << "\n";
            curr = curr->next;
        }
    }
};

// ============================================================
// PART 2: PRIORITY QUEUE USING A SORTED SINGLY LINKED LIST
// ============================================================
class SortedPriorityQueue {
private:
    QNode* head;

public:
    SortedPriorityQueue() : head(nullptr) {}

    bool isEmpty() {
        return head == nullptr;
    }

    // Insert in ascending priority order (1 before 2 before 3).
    // Using <= keeps equal-priority items in FIFO arrival order.
    void insert(RideRecord rec) {
        QNode* newNode = new QNode{rec, nullptr};
        if (head == nullptr || rec.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            QNode* curr = head;
            while (curr->next != nullptr && curr->next->data.priority <= rec.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    bool removeMin(RideRecord& served) {
        if (isEmpty()) return false;
        QNode* temp = head;
        served = temp->data;
        head = head->next;
        delete temp;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "  (Priority Queue is empty)\n";
            return;
        }
        QNode* curr = head;
        while (curr != nullptr) {
            cout << "  ";
            printRecord(curr->data);
            cout << "\n";
            curr = curr->next;
        }
    }
};

// ============================================================
// PART 3: DEQUE USING A DOUBLY LINKED LIST
// ============================================================
struct DNode {
    RideRecord data;
    DNode* prev;
    DNode* next;
};

class LinkedDeque {
private:
    DNode* frontPtr;
    DNode* rearPtr;

public:
    LinkedDeque() : frontPtr(nullptr), rearPtr(nullptr) {}

    bool isEmpty() {
        return frontPtr == nullptr;
    }

    void insertFront(RideRecord rec) {
        DNode* newNode = new DNode{rec, nullptr, frontPtr};
        if (isEmpty()) {
            frontPtr = rearPtr = newNode;
        } else {
            frontPtr->prev = newNode;
            frontPtr = newNode;
        }
    }

    void insertRear(RideRecord rec) {
        DNode* newNode = new DNode{rec, rearPtr, nullptr};
        if (isEmpty()) {
            frontPtr = rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
    }

    bool deleteFront(RideRecord& removed) {
        if (isEmpty()) {
            cout << "Deque is empty! Cannot delete from front.\n";
            return false;
        }
        DNode* temp = frontPtr;
        removed = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr != nullptr) frontPtr->prev = nullptr;
        else rearPtr = nullptr;
        delete temp;
        return true;
    }

    bool deleteRear(RideRecord& removed) {
        if (isEmpty()) {
            cout << "Deque is empty! Cannot delete from rear.\n";
            return false;
        }
        DNode* temp = rearPtr;
        removed = temp->data;
        rearPtr = rearPtr->prev;
        if (rearPtr != nullptr) rearPtr->next = nullptr;
        else frontPtr = nullptr;
        delete temp;
        return true;
    }

    void display() {
        if (isEmpty()) {
            cout << "  (Deque is empty)\n";
            return;
        }
        DNode* curr = frontPtr;
        cout << "  Front -> ";
        while (curr != nullptr) {
            cout << curr->data.id << "(" << curr->data.passengerName << ", P" << curr->data.priority << ")";
            if (curr->next != nullptr) cout << " <-> ";
            curr = curr->next;
        }
        cout << " <- Rear\n";
    }
};

// ============================================================
// PART 4: LINEAR SEARCH, SORTING, AND BINARY SEARCH
// ============================================================
int linearSearch(RideRecord arr[], int n, const string& targetID, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == targetID) {
            return i;
        }
    }
    return -1;
}

void bubbleSortByID(RideRecord arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                RideRecord temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(RideRecord arr[], int n, const string& targetID, int& comparisons) {
    int low = 0, high = n - 1;
    comparisons = 0;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "  Iteration " << comparisons << ": low=" << low
             << ", mid=" << mid << " (ID=" << arr[mid].id << "), high=" << high << "\n";

        if (arr[mid].id == targetID) {
            return mid;
        } else if (arr[mid].id < targetID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// ============================================================
// PERSONALIZED DATA & MENU RUNNERS
// ============================================================
void loadData(RideRecord records[], int& N, RideRecord& vip, string& existingID, string& missingID) {
    // RR = 86, T = 8, U = 6
    // N = 8 + (86 mod 5) = 9
    N = 9;
    string names[9] = {
        "Sufiyan Raza", "Hamza Tariq", "Ayesha Khan",
        "Bilal Ahmed", "Zainab Noor", "Usman Ali",
        "Fatima Malik", "Saad Farooq", "Hira Siddiqui"
    };
    string routes[9] = {
        "UOH -> Main Bazar (Sedan)",
        "Sabzi Mandi -> GT Road (Bike)",
        "Khalabat -> Panian (Mini)",
        "Tipu Sultan Rd -> Hattar (Sedan)",
        "Telephone Colony -> Circular Rd (Mini)",
        "Sarai Saleh -> UOH (Bike)",
        "Darband Adda -> Hospital (Sedan)",
        "Shah Maqsood -> Main Chowk (Mini)",
        "Ghazi -> Bus Stand (Sedan)"
    };

    int T = 8, U = 6; // RR = 86 -> T = 8, U = 6
    for (int k = 1; k <= N; k++) {
        string seq = (k < 10) ? ("0" + to_string(k)) : to_string(k);
        records[k - 1].id = "86" + seq;
        records[k - 1].passengerName = names[k - 1];
        records[k - 1].routeDetails = routes[k - 1];
        records[k - 1].priority = ((k * (U + 2) + T) % 3) + 1;
    }

    vip = {"8699", "VIP Ride - Kamran Shah", "UOH -> Islamabad Airport (VIP)", 1};
    existingID = "8606"; // 86 followed by ((86 mod 9) + 1) = 06
    missingID  = "8600"; // 86 followed by 00
}

void runPart1(RideRecord records[], int N) {
    cout << "\n--- PART 1: QUEUE USING LINKED LIST ---\n";
    LinkedQueue q;

    cout << "\n[1] Enqueuing all " << N << " records:\n";
    for (int i = 0; i < N; i++) q.enqueue(records[i]);
    q.display();

    cout << "\n[2] Dequeuing first 3 records one by one:\n";
    RideRecord temp;
    for (int i = 1; i <= 3; i++) {
        q.dequeue(temp);
        cout << "  After Dequeue #" << i << " (Removed ";
        printRecord(temp);
        cout << "):\n";
        cout << "    Front : "; printRecord(q.front()); cout << "\n";
        cout << "    Rear  : "; printRecord(q.rear()); cout << "\n";
        cout << "    Size  : " << q.size() << "\n";
    }

    cout << "\n[3] Emptying remaining records & testing empty dequeue:\n";
    while (!q.isEmpty()) q.dequeue(temp);
    cout << "  Queue size now: " << q.size() << "\n";
    cout << "  Attempting dequeue on empty queue -> ";
    q.dequeue(temp);
}

void runPart2(RideRecord records[], int N) {
    cout << "\n--- PART 2: PRIORITY QUEUE USING SORTED LINKED LIST ---\n";
    SortedPriorityQueue pq;

    for (int i = 0; i < N; i++) {
        cout << "\nInserting ";
        printRecord(records[i]);
        cout << ":\n";
        pq.insert(records[i]);
        pq.display();
    }

    cout << "\nServing Order (Priority 1 -> 2 -> 3, FIFO for ties):\n";
    RideRecord served;
    int step = 1;
    while (pq.removeMin(served)) {
        cout << "  Serve #" << step++ << ": ";
        printRecord(served);
        cout << "\n";
    }
}

void runPart3(RideRecord records[], int N, RideRecord vip) {
    cout << "\n--- PART 3: DEQUE IMPLEMENTATION ---\n";
    LinkedDeque dq;

    cout << "\n[1] Inserting all " << N << " original records at REAR:\n";
    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);
        cout << "After insertRear(" << records[i].id << "):\n";
        dq.display();
    }

    cout << "\n[2] Inserting VIP record (" << vip.id << ") at FRONT:\n";
    dq.insertFront(vip);
    dq.display();

    RideRecord rem;
    cout << "\n[3] Removing most recently arrived original record from REAR:\n";
    dq.deleteRear(rem);
    cout << "  Removed from Rear: "; printRecord(rem); cout << "\n";
    dq.display();

    cout << "\n[4] Demonstrating deleteFront():\n";
    dq.deleteFront(rem);
    cout << "  Removed from Front: "; printRecord(rem); cout << "\n";
    dq.display();
}

void runPart4(RideRecord records[], int N, const string& existingID, const string& missingID) {
    cout << "\n--- PART 4: SEARCHING IN UNSORTED AND SORTED ARRAYS ---\n";
    RideRecord arr[15];
    for (int i = 0; i < N; i++) arr[i] = records[i];

    int comps = 0, idx = -1;

    cout << "\n[A] Linear Search:\n";
    idx = linearSearch(arr, N, existingID, comps);
    cout << "  Search Existing ID (" << existingID << "): "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons = " << comps << "\n";

    idx = linearSearch(arr, N, missingID, comps);
    cout << "  Search Missing ID  (" << missingID << "): "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons = " << comps << "\n";

    cout << "\n[B] Sorting array by ID & Binary Search:\n";
    bubbleSortByID(arr, N);
    cout << "  Sorted IDs: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n";

    cout << "\n  Binary Search for Existing ID (" << existingID << "):\n";
    idx = binarySearch(arr, N, existingID, comps);
    cout << "  Result: " << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Total Comparisons = " << comps << "\n";

    cout << "\n  Binary Search for Missing ID (" << missingID << "):\n";
    idx = binarySearch(arr, N, missingID, comps);
    cout << "  Result: " << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Total Comparisons = " << comps << "\n";
}

int main() {
    RideRecord records[15];
    RideRecord vip;
    int N = 0;
    string existingID, missingID;

    loadData(records, N, vip, existingID, missingID);
    printBanner();

    int choice;
    do {
        cout << "\n========= RIDE-HAILING DISPATCH MENU =========\n";
        cout << "1. Part 1 - Queue (Linked List)\n";
        cout << "2. Part 2 - Priority Queue (Sorted Linked List)\n";
        cout << "3. Part 3 - Deque (Doubly Linked List)\n";
        cout << "4. Part 4 - Linear & Binary Search\n";
        cout << "5. Run All Parts (1 to 4)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1: runPart1(records, N); break;
            case 2: runPart2(records, N); break;
            case 3: runPart3(records, N, vip); break;
            case 4: runPart4(records, N, existingID, missingID); break;
            case 5:
                runPart1(records, N);
                runPart2(records, N);
                runPart3(records, N, vip);
                runPart4(records, N, existingID, missingID);
                break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
