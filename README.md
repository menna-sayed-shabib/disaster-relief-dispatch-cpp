# Disaster Relief & Emergency Dispatch System (C++ Data Structures & OOP)
Console-based emergency dispatch and relief logistics system developed in C++ using Data Structures and Object-Oriented Programming (OOP).
Academic project developed in Computer Science (Faculty of Computers and Artificial Intelligence).

## Core Data Structures
- Max-Heap Priority Queue (MaxPriorityQueue): Ranks emergency requests by `severity`, then `priority`, then `arrivalTime`.
- Template Doubly Linked List (DoublyLinkedList<T>): Tracks active relief convoys with forward/backward movement and removal by truck ID.
- Hash Table with Chaining (TrackingHashTable): Provides fast lookup and status updates by tracking ID.

## OOP & System Design
- Domain classes: `SupplyItem`, `EmergencyRequest`, `ReliefTruck`
- Coordinator class: `DispatchSystem` combining the priority queue, convoy list, and tracking table
- Exception handling with `std::runtime_error` for empty/out-of-range operations

## Project Structure
- `data_structures_project.cpp` — single-file C++ console application

## How to Run
Compile `data_structures_project.cpp` with a C++ compiler (such as `g++` or MSVC `cl`) and run the generated executable:

```bash
g++ -std=c++17 data_structures_project.cpp -o dispatch_system
./dispatch_system
```
## Screenshots
![Console Output](console-output.png)
![Add Emergency Request](add-request.png)
