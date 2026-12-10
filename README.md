Flight Management System

Data Structures and Algorithms (DSA) Project

Project Overview:
The Flight Management System is a C++ console-based project developed using fundamental Data Structures and Algorithms concepts. It manages flight records, departure priorities, and airport routes through three different data structures.

Module 1: Flight Records Management (Binary Search Tree)

A Binary Search Tree (BST) is used to maintain the master database of flights.

Features:
Add new flight records.
Search for flights using Flight ID.
Delete flight records.
Display flight records in sorted order.
Find the cheapest flight.
Calculate estimated arrival time.
Save and load flight records using flights.txt.

Key Concept: Binary Search Tree (BST).

Module 2: Departure Priority Management (Max-Heap)

A Max-Heap is implemented to manage flights according to their departure priority.

Features:

Register flights from the master database into the departure queue.
View the next flight based on priority.
Declare flight emergencies.
Report flight delays.
Remove or clear flights from the departure queue.
Maintain priority using flight status, delays, departure time, and Flight ID.
Save and load the departure queue using priority_flights.txt.

Key Concept: Max-Heap / Priority Queue.
Important: Removing a flight from the departure queue does not automatically delete its record from the master BST database.

Module 3: Airport Network Management (Graph)

A Graph is implemented to represent connections between airports.

Features:
Represent airports as vertices.
Represent available flights as directed edges.
Connect source and destination airports using Flight IDs.
Find routes between airports.
Find routes based on minimum number of legs.
Find routes based on lowest total fare.
Synchronize graph connections with the departure priority queue.

Key Concept: Graphs and Graph Traversal.





