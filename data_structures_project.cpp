#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

class SupplyItem {
public:
    string itemName;
    int quantity;
    string unit;

    SupplyItem() {
        itemName = "";
        quantity = 0;
        unit = "";
    }

    SupplyItem(string name, int qty, string u) {
        itemName = name;
        quantity = qty;
        unit = u;
    }

    void display() const {
        cout << "[" << itemName << " | Qty: " << quantity << " " << unit << "]";
    }
};

class EmergencyRequest {
public:
    string trackingId;
    int priority;       
    int severity;       
    string area;
    int arrivalTime;    
    string status;      
    SupplyItem neededSupply;

    EmergencyRequest() {
        trackingId = "";
        priority = 0;
        severity = 0;
        area = "";
        arrivalTime = 0;
        status = "Pending";
    }

    EmergencyRequest(string id, int prio, int sev, string loc, int time, SupplyItem supply) {
        trackingId = id;
        priority = prio;
        severity = sev;
        area = loc;
        arrivalTime = time;
        status = "Pending";
        neededSupply = supply;
    }

    bool isHigherThan(const EmergencyRequest& other) const {
        if (severity != other.severity) {
            return severity > other.severity;
        }
        if (priority != other.priority) {
            return priority > other.priority;
        }
        return arrivalTime < other.arrivalTime;
    }

    void display() const {
        cout << "ID: " << trackingId
             << " | Area: " << area
             << " | Severity: " << severity
             << " | Priority: " << priority
             << " | Time: " << arrivalTime
             << " | Status: " << status
             << " | Supply: ";
        neededSupply.display();
        cout << endl;
    }
};

class ReliefTruck {
public:
    string truckId;
    int availableLoad;
    string status;      
    string route;       
    string assignedId;  

    ReliefTruck() {
        truckId = "";
        availableLoad = 0;
        status = "Available";
        route = "";
        assignedId = "";
    }

    ReliefTruck(string id, int load, string st, string r, string reqId = "") {
        truckId = id;
        availableLoad = load;
        status = st;
        route = r;
        assignedId = reqId;
    }

    void display() const {
        cout << "Truck: " << truckId
             << " | Load: " << availableLoad
             << " | Status: " << status
             << " | Route: " << route;
        if (assignedId != "") {
            cout << " | Task ID: " << assignedId;
        }
        cout << endl;
    }
};

class MaxPriorityQueue {
private:
    vector<EmergencyRequest> heap;

    int parent(int i) const {
        return (i - 1) / 2;
    }

    int leftChild(int i) const {
        return 2 * i + 1;
    }

    int rightChild(int i) const {
        return 2 * i + 2;
    }

    void heapifyUp(int index) {
        while (index > 0 && heap[index].isHigherThan(heap[parent(index)])) {
            EmergencyRequest temp = heap[index];
            heap[index] = heap[parent(index)];
            heap[parent(index)] = temp;
            index = parent(index);
        }
    }

    void heapifyDown(int index) {
        int n = heap.size();
        while (true) {
            int largest = index;
            int left = leftChild(index);
            int right = rightChild(index);

            if (left < n && heap[left].isHigherThan(heap[largest])) {
                largest = left;
            }
            if (right < n && heap[right].isHigherThan(heap[largest])) {
                largest = right;
            }

            if (largest != index) {
                EmergencyRequest temp = heap[index];
                heap[index] = heap[largest];
                heap[largest] = temp;
                index = largest;
            } else {
                break;
            }
        }
    }

public:
    MaxPriorityQueue() {}

    bool isEmpty() const {
        return heap.size() == 0;
    }

    int size() const {
        return heap.size();
    }

    void enqueue(const EmergencyRequest& req) {
        heap.push_back(req);
        heapifyUp(heap.size() - 1);
    }

    EmergencyRequest peek() const {
        if (isEmpty()) {
            throw runtime_error("Priority Queue is empty!");
        }
        return heap[0];
    }

    EmergencyRequest dequeue() {
        if (isEmpty()) {
            throw runtime_error("Priority Queue is empty!");
        }
        EmergencyRequest topItem = heap[0];
        int lastIndex = heap.size() - 1;
        heap[0] = heap[lastIndex];
        heap.erase(heap.end() - 1);

        if (!isEmpty()) {
            heapifyDown(0);
        }
        return topItem;
    }

    bool updateRequestPriority(string trackingId, int newSeverity, int newPriority) {
        for (int i = 0; i < (int)heap.size(); i++) {
            if (heap[i].trackingId == trackingId) {
                heap[i].severity = newSeverity;
                heap[i].priority = newPriority;
                heapifyUp(i);
                heapifyDown(i);
                return true;
            }
        }
        return false;
    }

    void displayAll() const {
        if (isEmpty()) {
            cout << "No pending emergency requests." << endl;
            return;
        }
        for (int i = 0; i < (int)heap.size(); i++) {
            cout << (i + 1) << ". ";
            heap[i].display();
        }
    }
};

template <typename T>
class DNode {
public:
    T element;
    DNode<T>* next;
    DNode<T>* prev;

    DNode() {
        next = nullptr;
        prev = nullptr;
    }

    DNode(T element) {
        this->element = element;
        next = nullptr;
        prev = nullptr;
    }
};

template <typename T>
class DoublyLinkedList {
private:
    DNode<T>* head;
    DNode<T>* tail;
    int size;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    int count() const {
        return size;
    }

    bool isEmpty() const {
        return size == 0;
    }

    void insertFirst(T new_data) {
        DNode<T>* newNode = new DNode<T>(new_data);
        if (head == nullptr) {
            newNode->next = nullptr;
            newNode->prev = nullptr;
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            newNode->prev = nullptr;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void append(T new_data) {
        DNode<T>* newNode = new DNode<T>(new_data);
        if (head == nullptr) {
            newNode->next = nullptr;
            newNode->prev = nullptr;
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            newNode->next = nullptr;
            tail = newNode;
        }
        size++;
    }

    T removeFirst() {
        if (size == 0) {
            throw runtime_error("No elements in the list");
        } else {
            DNode<T>* delptr = head;
            head = head->next;
            if (head != nullptr) {
                head->prev = nullptr;
            }
            size--;
            if (head == nullptr) {
                tail = nullptr;
            }
            T element = delptr->element;
            delete delptr;
            return element;
        }
    }

    T removeLast() {
        if (size == 0) {
            throw runtime_error("No elements in the list");
        } else if (size == 1) {
            DNode<T>* delptr = head;
            head = tail = nullptr;
            size = 0;
            T element = delptr->element;
            delete delptr;
            return element;
        } else {
            DNode<T>* delptr = tail;
            tail = tail->prev;
            tail->next = nullptr;
            size--;
            T element = delptr->element;
            delete delptr;
            return element;
        }
    }

    T removeAt(int index) {
        if (index < 0 || index >= size) {
            throw runtime_error("Index out of range");
        } else if (index == 0) {
            return removeFirst();
        } else if (index == size - 1) {
            return removeLast();
        } else {
            DNode<T>* previous = head;
            for (int i = 1; i < index; i++) {
                previous = previous->next;
            }
            DNode<T>* current = previous->next;
            previous->next = current->next;
            current->next->prev = previous;
            size--;
            T element = current->element;
            delete current;
            return element;
        }
    }

    bool removeByTruckId(string id) {
        DNode<T>* current = head;
        int idx = 0;
        while (current != nullptr) {
            if (current->element.truckId == id) {
                removeAt(idx);
                return true;
            }
            current = current->next;
            idx++;
        }
        return false;
    }

    bool moveBackward(string id) {
        DNode<T>* current = head;
        while (current != nullptr) {
            if (current->element.truckId == id) {
                if (current->prev != nullptr) {
                    current->element.route = current->prev->element.route;
                    current->element.status = "Returning";
                    return true;
                } else {
                    current->element.status = "Returning to Depot";
                    return true;
                }
            }
            current = current->next;
        }
        return false;
    }

    bool moveForward(string id) {
        DNode<T>* current = head;
        while (current != nullptr) {
            if (current->element.truckId == id) {
                if (current->next != nullptr) {
                    current->element.route = current->next->element.route;
                    current->element.status = "On Mission";
                } else {
                    current->element.status = "At Final Point";
                }
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void printForward() const {
        DNode<T>* current = head;
        if (current == nullptr) {
            cout << "Convoy list is empty." << endl;
            return;
        }
        while (current != nullptr) {
            current->element.display();
            current = current->next;
        }
    }

    void printBackward() const {
        DNode<T>* current = tail;
        if (current == nullptr) {
            cout << "Convoy list is empty." << endl;
            return;
        }
        while (current != nullptr) {
            current->element.display();
            current = current->prev;
        }
    }
};

class HashEntry {
public:
    string trackingId;
    EmergencyRequest request;
    string truckInfo;
    HashEntry* next;

    HashEntry(string id, EmergencyRequest req, string tInfo = "Unassigned") {
        trackingId = id;
        request = req;
        truckInfo = tInfo;
        next = nullptr;
    }
};

class TrackingHashTable {
private:
    static const int TABLE_SIZE = 10;
    HashEntry* buckets[TABLE_SIZE];

    int hashFunction(const string& key) const {
        int sum = 0;
        for (int i = 0; i < (int)key.length(); i++) {
            sum = sum + (int)key[i];
        }
        return sum % TABLE_SIZE;
    }

public:
    TrackingHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    void insertOrUpdate(const EmergencyRequest& req, string truckInfo = "Unassigned") {
        int index = hashFunction(req.trackingId);
        HashEntry* current = buckets[index];

        while (current != nullptr) {
            if (current->trackingId == req.trackingId) {
                current->request = req;
                current->truckInfo = truckInfo;
                return;
            }
            current = current->next;
        }

        HashEntry* newEntry = new HashEntry(req.trackingId, req, truckInfo);
        newEntry->next = buckets[index];
        buckets[index] = newEntry;
    }

    bool updateStatusAndTruck(string trackingId, string newStatus, string newTruckInfo, int newPrio = -1, int newSev = -1) {
        int index = hashFunction(trackingId);
        HashEntry* current = buckets[index];
        while (current != nullptr) {
            if (current->trackingId == trackingId) {
                current->request.status = newStatus;
                current->truckInfo = newTruckInfo;
                if (newPrio != -1) current->request.priority = newPrio;
                if (newSev != -1) current->request.severity = newSev;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool searchById(string trackingId) const {
        int index = hashFunction(trackingId);
        HashEntry* current = buckets[index];
        while (current != nullptr) {
            if (current->trackingId == trackingId) {
                cout << "--- Tracking Found (Bucket " << index << ") ---" << endl;
                current->request.display();
                cout << "Assigned Truck: " << current->truckInfo << endl;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void displayAll() const {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashEntry* current = buckets[i];
            if (current != nullptr) {
                cout << "Bucket [" << i << "]:" << endl;
                while (current != nullptr) {
                    cout << "  -> ";
                    current->request.display();
                    cout << "     Truck: " << current->truckInfo << endl;
                    current = current->next;
                }
            }
        }
    }
};

class DispatchSystem {
private:
    MaxPriorityQueue requestQueue;
    DoublyLinkedList<ReliefTruck> convoyList;
    TrackingHashTable trackingTable;

public:
    void addEmergencyRequest(string id, int priority, int severity, string area, int arrivalTime,
                           string itemName, int qty, string unit) {
        SupplyItem item(itemName, qty, unit);
        EmergencyRequest req(id, priority, severity, area, arrivalTime, item);
        requestQueue.enqueue(req);
        trackingTable.insertOrUpdate(req, "Waiting for Dispatch");
        cout << "Request " << id << " added successfully." << endl;
    }

    void dispatchHighestPriority(string truckId, int load, string route) {
        if (requestQueue.isEmpty()) {
            cout << "No emergency requests to dispatch!" << endl;
            return;
        }
        EmergencyRequest topReq = requestQueue.dequeue();
        topReq.status = "Dispatched";

        ReliefTruck truck(truckId, load, "On Mission", route, topReq.trackingId);
        convoyList.append(truck);
        trackingTable.insertOrUpdate(topReq, truckId + " (" + route + ")");

        cout << "Dispatched Truck " << truckId << " for Request " << topReq.trackingId
             << " (" << topReq.area << ", Severity " << topReq.severity << ")." << endl;
    }

    void updatePriority(string trackingId, int newSeverity, int newPriority) {
        bool ok = requestQueue.updateRequestPriority(trackingId, newSeverity, newPriority);
        trackingTable.updateStatusAndTruck(trackingId, "Pending", "Waiting for Dispatch", newPriority, newSeverity);
        if (ok) {
            cout << "Updated priority/severity for " << trackingId << endl;
        } else {
            cout << "Request not found in pending queue (may already be dispatched)." << endl;
        }
    }

    void completeMission(string truckId, string trackingId) {
        bool removed = convoyList.removeByTruckId(truckId);
        trackingTable.updateStatusAndTruck(trackingId, "Completed", truckId + " (Mission Completed)");
        if (removed) {
            cout << "Mission completed and truck " << truckId << " removed from active convoy list." << endl;
        } else {
            cout << "Truck not found in active convoy list." << endl;
        }
    }

    void moveTruck(string truckId, int direction) {
        if (direction == 1) {
            if (convoyList.moveForward(truckId)) {
                cout << "Truck " << truckId << " moved forward." << endl;
            } else {
                cout << "Truck not found." << endl;
            }
        } else {
            if (convoyList.moveBackward(truckId)) {
                cout << "Truck " << truckId << " moved backward / returning." << endl;
            } else {
                cout << "Truck not found." << endl;
            }
        }
    }

    void trackItem(string trackingId) const {
        if (!trackingTable.searchById(trackingId)) {
            cout << "No record found with Tracking ID: " << trackingId << endl;
        }
    }

    void showPendingRequests() const {
        cout << "\n=== Pending Emergency Requests (Sorted by Heap Root) ===" << endl;
        requestQueue.displayAll();
    }

    void showConvoysForward() const {
        cout << "\n=== Active Relief Convoys (Forward) ===" << endl;
        convoyList.printForward();
    }

    void showConvoysBackward() const {
        cout << "\n=== Active Relief Convoys (Backward) ===" << endl;
        convoyList.printBackward();
    }

    void showAllTracking() const {
        cout << "\n=== All Tracked Requests & Shipments ===" << endl;
        trackingTable.displayAll();
    }
};

int main() {
    DispatchSystem system;

    system.addEmergencyRequest("REQ101", 7, 9, "North Flood Zone", 1, "Medical Kits", 50, "boxes");
    system.addEmergencyRequest("REQ102", 9, 9, "Central Quake Area", 2, "Drinking Water", 200, "packs");
    system.addEmergencyRequest("REQ103", 5, 6, "East Shelter", 3, "Blankets", 120, "units");
    system.addEmergencyRequest("REQ104", 8, 9, "North Flood Zone", 1, "Insulin", 30, "boxes");

    int choice;
    do {
        cout << "\n--- Disaster Relief & Emergency Dispatch System ---" << endl;
        cout << "1. Add Emergency Request" << endl;
        cout << "2. Dispatch Highest Priority Request" << endl;
        cout << "3. Update Request Severity / Priority" << endl;
        cout << "4. Move Convoy Truck (Forward / Backward)" << endl;
        cout << "5. Complete Mission & Remove Truck" << endl;
        cout << "6. Search by Tracking ID (Hash Table)" << endl;
        cout << "7. Display Pending Requests (Heap)" << endl;
        cout << "8. Display Convoys (Forward / Backward)" << endl;
        cout << "9. Display All Tracking Records" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string id, area, itemName, unit;
            int prio, sev, time, qty;
            cout << "Tracking ID: ";
            cin >> id;
            cout << "Severity (1-10): ";
            cin >> sev;
            cout << "Priority: ";
            cin >> prio;
            cout << "Arrival Time: ";
            cin >> time;
            cout << "Area (one word, e.g. Cairo): ";
            cin >> area;
            cout << "Supply Item Name (one word, e.g. Water): ";
            cin >> itemName;
            cout << "Quantity: ";
            cin >> qty;
            cout << "Unit (e.g. boxes): ";
            cin >> unit;
            system.addEmergencyRequest(id, prio, sev, area, time, itemName, qty, unit);
        } else if (choice == 2) {
            string truckId, route;
            int load;
            cout << "Truck ID: ";
            cin >> truckId;
            cout << "Available Load: ";
            cin >> load;
            cout << "Route (one word or underscore, e.g. Depot_to_ZoneA): ";
            cin >> route;
            system.dispatchHighestPriority(truckId, load, route);
        } else if (choice == 3) {
            string id;
            int newSev, newPrio;
            cout << "Tracking ID: ";
            cin >> id;
            cout << "New Severity: ";
            cin >> newSev;
            cout << "New Priority: ";
            cin >> newPrio;
            system.updatePriority(id, newSev, newPrio);
        } else if (choice == 4) {
            string truckId;
            int dir;
            cout << "Truck ID: ";
            cin >> truckId;
            cout << "Direction (1 = Forward, 2 = Backward): ";
            cin >> dir;
            system.moveTruck(truckId, dir);
        } else if (choice == 5) {
            string truckId, reqId;
            cout << "Truck ID: ";
            cin >> truckId;
            cout << "Completed Request Tracking ID: ";
            cin >> reqId;
            system.completeMission(truckId, reqId);
        } else if (choice == 6) {
            string id;
            cout << "Enter Tracking ID: ";
            cin >> id;
            system.trackItem(id);
        } else if (choice == 7) {
            system.showPendingRequests();
        } else if (choice == 8) {
            int dir;
            cout << "1. Forward | 2. Backward: ";
            cin >> dir;
            if (dir == 1) system.showConvoysForward();
            else system.showConvoysBackward();
        } else if (choice == 9) {
            system.showAllTracking();
        } else if (choice == 0) {
            cout << "Exiting system..." << endl;
        } else {
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);

    return 0;
}