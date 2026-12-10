#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <cstdlib>
using namespace std;

//  MODULE 1: BST 
struct flightRecord {
    string source, destination, airline, status;
    int flightID, departureTime, flightDuration, ticketPrice, delayMinutes = 0;
    flightRecord* left = nullptr;
    flightRecord* right = nullptr;
};

class flightManagementSystem {
    flightRecord* root = nullptr;
    int noOfFlights = 0;
    string file = "flights.txt";

    flightRecord* addflight(flightRecord* root, flightRecord* flight) {  // add a flight to the BST
        if (root == nullptr) {
            return flight;
        }
        else if (flight->flightID < root->flightID) {   //add to the left is ID < root
            root->left = addflight(root->left, flight);
        }
        else if (flight->flightID > root->flightID) {     // add to the right if ID > root
            root->right = addflight(root->right, flight);
        }
        return root;
    }

    flightRecord* searchflight(flightRecord* root, int flightID) {  //search a flight using flight ID
        if (root == nullptr || root->flightID == flightID) {
            return root;
        }
        else if (flightID < root->flightID) {
            return searchflight(root->left, flightID);
        }
        else {
            return searchflight(root->right, flightID);
        }
    }

    flightRecord* findmin(flightRecord* root) {  //inorder succesor (for deletion)
        while (root->left != nullptr) {
            root = root->left;
        }
        return root;
    }

    flightRecord* deleteflight(flightRecord* root, int flightID) {  // deletion using flight ID
        if (root == nullptr) {
            return root;
        }
        else if (flightID < root->flightID) {
            root->left = deleteflight(root->left, flightID);
        }
        else if (flightID > root->flightID) {
            root->right = deleteflight(root->right, flightID);
        }
        else {
            if (root->left == nullptr && root->right == nullptr) { // no child
                delete root;
                root = nullptr;
            }
            else if (root->left == nullptr) {  // only right child
                flightRecord* temp = root;
                root = root->right;
                delete temp;
            }
            else if (root->right == nullptr) {  // only left child
                flightRecord* temp = root;
                root = root->left;
                delete temp;
            }
            else {  // two children
                flightRecord* temp = findmin(root->right);
                root->flightID = temp->flightID;
                root->source = temp->source;
                root->destination = temp->destination;
                root->airline = temp->airline;
                root->status = temp->status;
                root->departureTime = temp->departureTime;
                root->flightDuration = temp->flightDuration;
                root->ticketPrice = temp->ticketPrice;
                root->delayMinutes = temp->delayMinutes;
                root->right = deleteflight(root->right, temp->flightID);
            }
        }
        return root;
    }

    int inputTime() {
        int hours, minutes;

        cout << "Enter hours: ";
        cin >> hours;

        cout << ":";
        cin >> minutes;

        if (hours < 0 || hours > 23 || minutes < 0 || minutes > 59) { // validity check for time
            cout << "Invalid time! Enter again." << endl;
            return inputTime();
        }

        return (hours * 60) + minutes;  // converting into minutes
    }

    void displayTime(int totalMinutes) {
        int hours = (totalMinutes / 60) % 24;  // 24 hour format for diplaying
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            cout << "0";
        }

        cout << hours << ":";

        if (minutes < 10) {
            cout << "0";
        }

        cout << minutes << endl;
    }

    void saveTime(ofstream& file, int totalMinutes) {  // saving time in file
        int hours = (totalMinutes / 60) % 24;
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            file << "0";
        }
        file << hours << ":";
        if (minutes < 10) {
            file << "0";
        }
        file << minutes;
    }

    int calculateArrival(flightRecord* flight) {
        return flight->departureTime + flight->flightDuration;
    }

    int calculateETA(flightRecord* flight) {
        return calculateArrival(flight) + flight->delayMinutes;
    }

    void displayOneFlight(flightRecord* flight) {
        cout << "\nFlight ID: " << flight->flightID << endl;
        // cout << "Source: " << flight->source << endl;
        // cout << "Destination: " << flight->destination << endl;
        // cout << "Airline: " << flight->airline << endl;

        cout << "Departure Time: ";
        displayTime(flight->departureTime);

        cout << "Flight Duration: ";
        displayTime(flight->flightDuration);

        cout << "Scheduled Arrival Time: ";
        displayTime(calculateArrival(flight));

        cout << "Ticket Price: " << flight->ticketPrice << endl;
        cout << "Status: " << flight->status << endl;

        if (flight->status == "CANCELLED") {
            cout << "ETA: Flight Cancelled" << endl;
        }
        else {
            cout << "Current ETA: ";
            displayTime(calculateETA(flight));
        }
    }

    void saveRecords(ofstream& file, flightRecord* root) {  // saving flight records in file Flights.txt
        if (root == nullptr) {
            return;
        }
        saveRecords(file, root->left);
        file << root->flightID << ",";
        file << root->source << ",";
        file << root->destination << ",";
        file << root->airline << ",";
        saveTime(file, root->departureTime);
        file << ",";
        saveTime(file, root->flightDuration);
        file << ",";
        file << root->ticketPrice << ",";
        file << root->status << ",";
        file << root->delayMinutes << endl;
        saveRecords(file, root->right);
    }

    void findCheapest(flightRecord* root, flightRecord*& cheapest_) {
        if (root == nullptr) {
            return;
        }
        if (cheapest_ == nullptr || root->ticketPrice < cheapest_->ticketPrice) {
            cheapest_ = root;
        }
        findCheapest(root->left, cheapest_);
        findCheapest(root->right, cheapest_);
    }

    void displayFlightIDs(flightRecord* root, bool& first) {
        if (root == nullptr) {
            return;
        }
        displayFlightIDs(root->left, first);
        if (first == false) {
            cout << ", ";
        }

        cout << root->flightID;
        first = false;

        displayFlightIDs(root->right, first);
    }

public:

    flightRecord* getRecord(int id) {
        return searchflight(root, id);
    }

    void loadFromFile() {
        ifstream inFile(file);
        if (!inFile) {
            cout << "BST file not found. Starting with an empty database." << endl;
            return;
        }

        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;

            string fields[9];
            int field = 0;
            string part = "";

            for (int i = 0; i <= (int)line.length(); i++) {
                if (i == (int)line.length() || line[i] == ',') {
                    if (field < 9) fields[field++] = part;
                    part = "";
                }
                else {
                    part += line[i];
                }
            }

            if (field != 9) {
                cout << "Skipping an invalid BST record." << endl;
                continue;
            }

            int id = atoi(fields[0].c_str());
            if (exists(id)) continue;

            flightRecord* flight = new flightRecord;
            flight->flightID = id;
            flight->source = fields[1];
            flight->destination = fields[2];
            flight->airline = fields[3];

            int h = atoi(fields[4].substr(0, 2).c_str());
            int m = atoi(fields[4].substr(3, 2).c_str());
            flight->departureTime = h * 60 + m;

            h = atoi(fields[5].substr(0, 2).c_str());
            m = atoi(fields[5].substr(3, 2).c_str());
            flight->flightDuration = h * 60 + m;

            flight->ticketPrice = atoi(fields[6].c_str());
            flight->status = fields[7];
            flight->delayMinutes = atoi(fields[8].c_str());

            root = addflight(root, flight);
            noOfFlights++;
        }
        inFile.close();
        cout << noOfFlights << " BST flights loaded." << endl;
    }

    void registerMasterFlight() {
        flightRecord* flight = new flightRecord;

        cout << "Enter Flight ID: ";
        cin >> flight->flightID;
        if (exists(flight->flightID)) {
            cout << "Flight ID already exists in BST." << endl;
            delete flight;
            return;
        }

        cout << "Enter Source Airport (one word): ";
        cin >> flight->source;
        cout << "Enter Destination Airport (one word): ";
        cin >> flight->destination;
        cout << "Enter Airline (one word): ";
        cin >> flight->airline;

        cout << "Enter Departure Time:" << endl;
        flight->departureTime = inputTime();
        cout << "Enter Flight Duration:" << endl;
        flight->flightDuration = inputTime();

        cout << "Enter Ticket Price: ";
        cin >> flight->ticketPrice;

        flight->status = "SCHEDULED";
        flight->delayMinutes = 0;

        root = addflight(root, flight);
        noOfFlights++;
        saveToFile();
        cout << "Master flight added to BST. Register it in the heap to make it available." << endl;
    }

    //  HELPER FUNCTIONS (used by the heap module) 
    bool exists(int id) {
        return searchflight(root, id) != nullptr;
    }

    void insertFromRunway(int id, int departure, int duration, int price, string status = "SCHEDULED", int delay = 0) {
        if (exists(id)) {
            return;
        }
        flightRecord* flight = new flightRecord;   // BST keeps its OWN copy
        flight->flightID = id;
        flight->departureTime = departure;
        flight->flightDuration = duration;
        flight->ticketPrice = price;
        flight->status = status;
        flight->delayMinutes = delay;
        root = addflight(root, flight);
        noOfFlights++;
        saveToFile();
    }

    void syncStatus(int id, string status, int delay) { // 
        flightRecord* flight = searchflight(root, id);
        if (flight == nullptr) {
            return;
        }
        flight->status = status;
        flight->delayMinutes = delay;
        saveToFile();
    }

    void saveToFile() {  // saving to file
        ofstream file(this->file);

        if (!file) {
            cout << "Unable to save flights!" << endl;
            return;
        }

        saveRecords(file, root);
        file.close();
    }

    void deleteFlight(int flightID) {
        if (searchflight(root, flightID) == nullptr) {
            cout << "Flight with this ID not found." << endl;
            return;
        }
        root = deleteflight(root, flightID);
        noOfFlights--;
        cout << "Flight has been deleted successfully." << endl;
        saveToFile();
    }

    void searchFlight(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight != nullptr) {
            displayOneFlight(flight);
        }
        else {
            cout << "Flight not found." << endl;
        }
    }

    void displayAllFlights() {
        if (root == nullptr) {
            cout << "No flights are yet available. add flights to display." << endl;
            return;
        }

        bool first = true;

        cout << "\n---- ALL FLIGHT IDs ----" << endl;
        displayFlightIDs(root, first);
        cout << endl;
    }

    void showETA(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight == nullptr) {
            cout << "Flight not found." << endl;
            return;
        }
        cout << "\n -- FLIGHT ETA -- " << endl;
        cout << "Flight ID: " << flight->flightID << endl;

        cout << "Departure Time: ";
        displayTime(flight->departureTime);

        if (flight->status == "CANCELLED") {
            cout << "Flight Status: CANCELLED" << endl;
            cout << "ETA is not available because the flight is cancelled." << endl;
            return;
        }
        cout << "Scheduled Arrival Time: ";
        displayTime(calculateArrival(flight));
        cout << "Current ETA: ";
        displayTime(calculateETA(flight));
        cout << "Flight Status: " << flight->status << endl;
        if (flight->status == "DELAYED") {
            cout << "Delay: " << flight->delayMinutes << " minutes" << endl;
        }
    }

    void cheapestFlight() {
        if (root == nullptr) {
            cout << "No flights available!" << endl;
            return;
        }
        flightRecord* cheapest = nullptr;
        findCheapest(root, cheapest);
        cout << "\n -- CHEAPEST FLIGHT -- " << endl;
        displayOneFlight(cheapest);
    }
};

//  MODULE 2: HEAP 
struct record {
    string source, destination, airline, status;
    int flightID, departuretime, arrivaltime, flightduration, ticketprice = 0;
    int priorityscore, delayedminutes = 0;
    record* right = nullptr;
    record* left = nullptr;
};

class Runwaymanagementsystem {

    record* flights[101];
    int total = 0;
    string file = "priority_flights.txt";
    flightManagementSystem& bst;   // link to module 1

public:
    Runwaymanagementsystem(flightManagementSystem& tree) : bst(tree) {
        loadFromFile();
    }

    ~Runwaymanagementsystem() {
        for (int i = 1; i <= total; i++) {
            delete flights[i];
        }
    }

    bool higherPriority(record* a, record* b) { // compares priority scores

        if (a->priorityscore != b->priorityscore) {
            return a->priorityscore > b->priorityscore;
        }
        if (a->departuretime != b->departuretime) {
            return a->departuretime < b->departuretime;
        }
        return a->flightID < b->flightID;
    }

    void heapify(record* A[], int i, int heapsize) { // maintains the heap property

        int L = i * 2;
        int R = i * 2 + 1;
        int largest = i;

        if (L <= heapsize && higherPriority(A[L], A[largest])) {
            largest = L;
        }
        if (R <= heapsize && higherPriority(A[R], A[largest])) {
            largest = R;
        }

        if (largest != i) {
            record* temp = A[i];
            A[i] = A[largest];
            A[largest] = temp;

            heapify(A, largest, heapsize);
        }
    }

    void buildheap(record* A[], int n, int& heapsize) { // builds a heap from array

        heapsize = n;

        for (int i = n / 2; i >= 1; i--) {
            heapify(A, i, heapsize);
        }
    }

    void heapsort(record* A[], int n) { // sorts the array 

        int heapsize;
        buildheap(A, n, heapsize);
        for (int i = n; i >= 2; i--) {

            record* temp = A[i];
            A[i] = A[1];
            A[1] = temp;
            heapsize--;

            heapify(A, 1, heapsize);
        }
    }
    int inputTime() {
        int hours, minutes;
        char colon;

        cout << "Enter time (HH:MM): ";
        cin >> hours >> colon >> minutes;

        if (colon != ':' || hours < 0 || hours > 23 ||
            minutes < 0 || minutes > 59) {
            cout << "Invalid time. Enter again." << endl;
            return inputTime();
        }

        return hours * 60 + minutes;
    }

    void displayTime(int totalMinutes) { // display time in HH:MM format
        int hours = (totalMinutes / 60); //% 24;  
        int minutes = totalMinutes % 60;

        if (hours < 10) {
            cout << "0";
        }
        cout << hours << ":";
        if (minutes < 10) {
            cout << "0";
        }
        cout << minutes << endl;
    }

    void insert(record* r) { // insert a new flight into heap

        if (total >= 100) {
            cout << "there is no more capacity. " << endl;
            delete r;
            return;
        }
        total++;
        flights[total] = r;
        int i = total;
        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {
            record* temp = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp;
            i = i / 2;
        }
    }

    int flightpriority(string stat, int delay) { // calculating flight priority

        if (stat == "scheduled") {
            return 100 + delay;
        }
        else if (stat == "delayed") {
            return 200 + delay;
        }
        else if (stat == "emergency") {
            return 300 + delay;
        }
        else {
            cout << "Invalid Status Entered" << endl;
            return 0;
        }
    }

    void Register() { // register an existing BST flight in the heap
        if (total >= 100) {
            cout << "There is no more capacity." << endl;
            return;
        }

        int id;
        cout << "Enter Flight ID to register in the heap: ";
        cin >> id;

        if (!bst.exists(id)) {
            cout << "Registration rejected: Flight ID is not present in the BST." << endl;
            return;
        }
        if (searchflight(id) != nullptr) {
            cout << "Registration rejected: Flight is already in the heap." << endl;
            return;
        }

        flightRecord* master = bst.getRecord(id);
        if (master == nullptr) return;

        record* temp = new record;
        temp->flightID = master->flightID;
        temp->source = master->source;
        temp->destination = master->destination;
        temp->airline = master->airline;
        temp->departuretime = master->departureTime;
        temp->flightduration = master->flightDuration;
        temp->arrivaltime = (master->departureTime + master->flightDuration) % 1440;
        temp->ticketprice = master->ticketPrice;
        temp->status = "scheduled";
        temp->delayedminutes = 0;
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);

        insert(temp);
        bst.syncStatus(id, "SCHEDULED", 0);
        saveToFile();
        cout << "Flight successfully registered in the heap." << endl;
    }

    void viewnextflight() { // view next flight 

        if (total == 0) {
            cout << "No Flights Registered." << endl;
            return;
        }

        record* temp = flights[1];

        cout << "\n-- NEXT FLIGHT --" << endl;

        cout << "Flight ID: " << temp->flightID << endl;
        cout << "Departure Time: ";
        displayTime(temp->departuretime);
        cout << "Arrival Time: ";
        displayTime(temp->arrivaltime);
        /* cout << "Duration: ";
         displayTime(temp->flightduration);
         cout << "Ticket Price: " << temp->ticketprice << endl;*/
        cout << "Status: " << temp->status << endl;
        cout << "Delayed Minutes: " << temp->delayedminutes << endl;
        cout << "Priority Score: " << temp->priorityscore << endl;
    }



    void clearflight() {

        if (total == 0) {
            cout << "No Flights Registered." << endl;
            return;
        }

        int id;
        cout << "Enter Flight ID to clear: ";
        cin >> id;

        int i = 1;

        while (i <= total && flights[i]->flightID != id) {
            i++;
        }

        if (i > total) {
            cout << "Flight ID not found in heap." << endl;
            return;
        }

        record* temp = flights[i];

        cout << "\n-- FLIGHT CLEARED FOR TAKEOFF --" << endl;
        cout << "Flight ID: " << temp->flightID << endl;
        cout << "Priority Score: " << temp->priorityscore << endl;

        bst.syncStatus(temp->flightID, "DEPARTED", temp->delayedminutes);

        flights[i] = flights[total];
        flights[total] = nullptr;
        total--;

        if (total > 0) {
            int heapsize;
            buildheap(flights, total, heapsize);
        }

        delete temp;

        saveToFile();

        cout << "Flight has been successfully cleared." << endl;
    }


    record* searchflight(int id) { // search flight 

        for (int i = 1; i <= total; i++) {

            if (flights[i]->flightID == id) {
                return flights[i];
            }
        }

        return nullptr;
    }

    void declareEmergency(int key) { // declare emergency

        record* temp = searchflight(key);

        if (temp == nullptr) {
            cout << "Flight Not Found!" << endl;
            return;
        }
        if (temp->status == "emergency") {

            cout << "Flight has Already been Declared as Emergency" << endl;
            return;
        }
        temp->status = "emergency";
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }
        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {
            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;
            i = i / 2;
        }
        bst.syncStatus(key, "EMERGENCY", temp->delayedminutes);
        saveToFile();

        cout << "Flight has been Successfully Declared as Emergency." << endl;
    }

    void displaydepartureboard() {  // display departure board

        if (total == 0) {
            cout << "There are no flights registered." << endl;
            return;
        }

        record* temp[101];

        for (int i = 1; i <= total; i++) {
            temp[i] = flights[i];
        }

        heapsort(temp, total);

        cout << "\n-- DEPARTURE BOARD --" << endl;

        for (int i = total; i >= 1; i--) {

            cout << "\nFlight ID: " << temp[i]->flightID << endl;
            cout << "Departure: ";
            displayTime(temp[i]->departuretime);
            cout << "Arrival: ";
            displayTime(temp[i]->arrivaltime);
            cout << "Duration: ";
            displayTime(temp[i]->flightduration);
            cout << "Status: " << temp[i]->status << endl;
            cout << "Delayed Minutes: " << temp[i]->delayedminutes << endl;
            cout << "Priority Score: " << temp[i]->priorityscore << endl;
        }
    }

    void reportdelay(int id) {  // report delay

        int min;

        if (total == 0) {
            cout << " There are no flights registered. " << endl;
            return;
        }

        record* temp = searchflight(id);

        if (temp == nullptr) {
            cout << "Flight Not Found!" << endl;
            return;
        }

        cout << "Enter Minutes of Delay (1-99): ";
        cin >> min;

        if (min < 1 || min > 99) {
            cout << "Invalid minutes!!" << endl;
            return;
        }

        temp->delayedminutes += min;

        if (temp->status == "emergency") {
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        }
        else {
            temp->status = "delayed";

            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        }

        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }

        while (i > 1 && higherPriority(flights[i], flights[i / 2])) {

            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;

            i = i / 2;
        }
        bst.syncStatus(id, "DELAYED", temp->delayedminutes);
        saveToFile();
        cout << "Delay has been successfully uploaded." << endl;
    }

    // used when a flight is cancelled/deleted: take it out of the heap
    void removeFromHeap(int id) {
        for (int i = 1; i <= total; i++) {
            if (flights[i]->flightID == id) {
                delete flights[i];
                flights[i] = flights[total];
                flights[total] = nullptr;
                total--;
                int heapsize;
                buildheap(flights, total, heapsize);
                saveToFile();
                return;
            }
        }
    }

    int getTotalFlights() {
        return total;
    }

    record* getFlightAt(int index) {
        if (index < 1 || index > total) return nullptr;
        return flights[index];
    }
    void saveTime(ofstream& file, int totalMinutes) {  // saving time in file
        int hours = (totalMinutes / 60) % 24;
        int minutes = totalMinutes % 60;
        if (hours < 10) {
            file << "0";
        }
        file << hours << ":";
        if (minutes < 10) {
            file << "0";
        }
        file << minutes;
    }

    void saveToFile() {
        ofstream outFile(file);

        if (!outFile) {
            cout << "Error opening file." << endl;
            return;
        }

        record* temp[101];

        // Copy heap records into a temporary array
        for (int i = 1; i <= total; i++) {
            temp[i] = flights[i];
        }

        // Sort the temporary array according to priority
        heapsort(temp, total);

        // Save from highest priority to lowest priority
        for (int i = total; i >= 1; i--) {
            outFile << temp[i]->flightID << " ";

            saveTime(outFile, temp[i]->departuretime);
            outFile << " ";

            saveTime(outFile, temp[i]->arrivaltime);
            outFile << " ";

            saveTime(outFile, temp[i]->flightduration);
            outFile << " ";

            outFile << temp[i]->delayedminutes << " ";
            outFile << temp[i]->status << endl;
        }

        outFile.close();
    }

    void loadFromFile() {
        ifstream inFile(file);
        if (!inFile) {
            cout << "Heap file not found. Starting with an empty heap." << endl;
            return;
        }

        int id, departureHours, departureMinutes;
        int arrivalHours, arrivalMinutes;
        int durationHours, durationMinutes;
        int delay;
        char colon1, colon2, colon3;
        string status;

        while (inFile >> id >> departureHours >> colon1 >> departureMinutes
            >> arrivalHours >> colon2 >> arrivalMinutes
            >> durationHours >> colon3 >> durationMinutes >> delay >> status) {

            if (total >= 100) break;
            if (colon1 != ':' || colon2 != ':' || colon3 != ':') {
                cout << "Invalid time format for heap entry " << id << ". Skipped." << endl;
                continue;
            }
            if (searchflight(id) != nullptr) continue;

            flightRecord* master = bst.getRecord(id);
            if (master == nullptr) {
                cout << "Heap entry " << id << " skipped: Flight ID is not in the BST." << endl;
                continue;
            }

            record* temp = new record;
            temp->flightID = id;
            temp->source = master->source;
            temp->destination = master->destination;
            temp->airline = master->airline;
            temp->departuretime = departureHours * 60 + departureMinutes;
            temp->arrivaltime = arrivalHours * 60 + arrivalMinutes;
            temp->flightduration = durationHours * 60 + durationMinutes;
            temp->ticketprice = master->ticketPrice;
            temp->delayedminutes = delay;
            temp->status = status;

            for (char& c : temp->status) c = (char)tolower((unsigned char)c);
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);

            insert(temp);
            string bstStatus = temp->status;
            for (char& c : bstStatus) c = (char)toupper((unsigned char)c);
            bst.syncStatus(id, bstStatus, delay);
        }

        inFile.close();
        cout << total << " valid flights loaded into the heap." << endl;
        saveToFile();
    }

};


// MODULE 3: AIRPORT NETWORK GRAPH
struct graphEdge {
    int destinationIndex;
    int flightID;
    graphEdge* next;
};

struct graphVertex {
    string airport;
    graphEdge* head;
};

class AirportGraph {
    graphVertex vertices[100];
    int vertexCount = 0;
    flightManagementSystem& bst;

    int findAirport(string name) {
        for (int i = 0; i < vertexCount; i++)
            if (vertices[i].airport == name) return i;
        return -1;
    }

    int addAirport(string name) {
        int index = findAirport(name);
        if (index != -1) return index;
        if (vertexCount >= 100) return -1;
        vertices[vertexCount].airport = name;
        vertices[vertexCount].head = nullptr;
        return vertexCount++;
    }

    void addEdge(int from, int to, int id) {
        graphEdge* edge = new graphEdge{ to, id, nullptr };
        if (vertices[from].head == nullptr || vertices[from].head->flightID > id) {
            edge->next = vertices[from].head;
            vertices[from].head = edge;
            return;
        }
        graphEdge* current = vertices[from].head;
        while (current->next != nullptr && current->next->flightID < id)
            current = current->next;
        edge->next = current->next;
        current->next = edge;
    }

    void clearGraph() {
        for (int i = 0; i < vertexCount; i++) {
            graphEdge* current = vertices[i].head;
            while (current != nullptr) {
                graphEdge* temp = current;
                current = current->next;
                delete temp;
            }
            vertices[i].head = nullptr;
        }
        vertexCount = 0;
    }

    void printAirportPath(int path[], int legs) {
        for (int i = 0; i <= legs; i++) {
            cout << vertices[path[i]].airport;
            if (i < legs) cout << " -> ";
        }
    }

    void dfsRoutes(int current, int destination, bool visited[],
        int airportPath[], int flightPath[], int legs, int fare,
        int& routeCount, int& lowestFare, int lowestFlights[],
        int& lowestLegs) {

        if (current == destination) {
            routeCount++;
            cout << "\nRoute " << routeCount << ": ";
            printAirportPath(airportPath, legs);
            cout << "\nFlight IDs: ";
            for (int i = 0; i < legs; i++)
                cout << flightPath[i] << (i + 1 < legs ? " -> " : "");
            cout << "\nLegs: " << legs << "\nTotal Fare: PKR " << fare << endl;

            if (fare < lowestFare) {
                lowestFare = fare;
                lowestLegs = legs;
                for (int i = 0; i < legs; i++) lowestFlights[i] = flightPath[i];
            }
            return;
        }
        if (legs == 4) return;

        graphEdge* edge = vertices[current].head;
        while (edge != nullptr) {
            int nextAirport = edge->destinationIndex;
            if (!visited[nextAirport]) {
                flightRecord* flight = bst.getRecord(edge->flightID);
                if (flight != nullptr) {
                    visited[nextAirport] = true;
                    airportPath[legs + 1] = nextAirport;
                    flightPath[legs] = edge->flightID;
                    dfsRoutes(nextAirport, destination, visited, airportPath,
                        flightPath, legs + 1, fare + flight->ticketPrice,
                        routeCount, lowestFare, lowestFlights, lowestLegs);
                    visited[nextAirport] = false;
                }
            }
            edge = edge->next;
        }
    }

public:
    AirportGraph(flightManagementSystem& tree) : bst(tree) {
        for (int i = 0; i < 100; i++) vertices[i].head = nullptr;
    }

    ~AirportGraph() { clearGraph(); }

    void rebuild(Runwaymanagementsystem& heap) {
        clearGraph();
        for (int i = 1; i <= heap.getTotalFlights(); i++) {
            record* active = heap.getFlightAt(i);
            if (active == nullptr) continue;
            flightRecord* master = bst.getRecord(active->flightID);
            if (master == nullptr) {
                cout << "Graph skipped heap Flight ID " << active->flightID
                    << ": not found in BST." << endl;
                continue;
            }
            int from = addAirport(master->source);
            int to = addAirport(master->destination);
            if (from != -1 && to != -1) addEdge(from, to, active->flightID);
        }
    }

    void displayNetwork() {
        cout << "\n--- AIRPORT NETWORK ---" << endl;
        if (vertexCount == 0) {
            cout << "No active flights in the network." << endl;
            return;
        }
        for (int i = 0; i < vertexCount; i++) {
            cout << "\n" << vertices[i].airport << ": ";
            graphEdge* edge = vertices[i].head;
            if (edge == nullptr) cout << "No outgoing flights";
            while (edge != nullptr) {
                cout << "[Flight " << edge->flightID << " -> "
                    << vertices[edge->destinationIndex].airport << "] ";
                edge = edge->next;
            }
            cout << endl;
        }
    }

    void reachableAirports(string source) {
        int start = findAirport(source);
        if (start == -1) {
            cout << "Airport not found." << endl;
            return;
        }
        bool visited[100] = { false };
        int queue[100], front = 0, rear = 0;
        visited[start] = true;
        queue[rear++] = start;
        cout << "Airports reachable from " << source << ": ";
        bool found = false;
        while (front < rear) {
            int current = queue[front++];
            graphEdge* edge = vertices[current].head;
            while (edge != nullptr) {
                int next = edge->destinationIndex;
                if (!visited[next]) {
                    visited[next] = true;
                    queue[rear++] = next;
                    if (next != start) {
                        cout << vertices[next].airport << " ";
                        found = true;
                    }
                }
                edge = edge->next;
            }
        }
        if (!found) cout << "No other airports";
        cout << endl;
    }

    void fewestLegRoute(string source, string destination) {
        int start = findAirport(source);
        int finish = findAirport(destination);
        if (start == -1 || finish == -1) {
            cout << "Airport not found." << endl;
            return;
        }

        int parent[100], d[100], parentFlight[100];
        bool visited[100] = { false };
        int queue[100], front = 0, rear = 0;
        for (int i = 0; i < vertexCount; i++) {
            parent[i] = -1;
            d[i] = -1;
            parentFlight[i] = -1;
        }

        visited[start] = true;
        d[start] = 0;
        queue[rear++] = start;

        while (front < rear) {
            int current = queue[front++];
            graphEdge* edge = vertices[current].head;
            while (edge != nullptr) {
                int next = edge->destinationIndex;
                if (!visited[next]) {
                    visited[next] = true;
                    parent[next] = current;
                    parentFlight[next] = edge->flightID;
                    d[next] = d[current] + 1;
                    queue[rear++] = next;
                }
                edge = edge->next;
            }
        }

        if (d[finish] == -1) {
            cout << "No route exists from " << source << " to " << destination << "." << endl;
            return;
        }

        int path[100], flightPath[100], count = 0;
        int current = finish;
        while (current != start) {
            path[count] = current;
            flightPath[count] = parentFlight[current];
            count++;
            current = parent[current];
        }
        path[count] = start;

        cout << "\n--- FEWEST-LEG ROUTE (BFS) ---\n";
        for (int i = count; i >= 0; i--) {
            cout << vertices[path[i]].airport;
            if (i > 0) cout << " --Flight " << flightPath[i - 1] << "--> ";
        }

        int totalFare = 0;
        for (int i = 0; i < count; i++) {
            flightRecord* flight = bst.getRecord(flightPath[i]);
            if (flight != nullptr) totalFare += flight->ticketPrice;
        }
        cout << "\nNumber of legs: " << d[finish] << endl;
        cout << "Total fare: PKR " << totalFare << endl;
    }

    void allRoutes(string source, string destination) {
        int start = findAirport(source);
        int finish = findAirport(destination);
        if (start == -1 || finish == -1) {
            cout << "Airport not found." << endl;
            return;
        }

        bool visited[100] = { false };
        int airportPath[5], flightPath[4], lowestFlights[4];
        int routeCount = 0, lowestFare = 2147483647, lowestLegs = 0;
        visited[start] = true;
        airportPath[0] = start;

        cout << "\n--- ALL ROUTES (MAXIMUM FOUR LEGS) ---" << endl;
        dfsRoutes(start, finish, visited, airportPath, flightPath, 0, 0,
            routeCount, lowestFare, lowestFlights, lowestLegs);

        if (routeCount == 0) {
            cout << "No route exists from " << source << " to " << destination << "." << endl;
            return;
        }
        cout << "\n--- LOWEST-FARE ROUTE ---" << endl;
        cout << "Flight IDs: ";
        for (int i = 0; i < lowestLegs; i++)
            cout << lowestFlights[i] << (i + 1 < lowestLegs ? " -> " : "");
        cout << "\nTotal fare: PKR " << lowestFare << endl;
    }
};

int main() {
    flightManagementSystem database;
    database.loadFromFile();                 // Load BST first

    Runwaymanagementsystem runway(database); // Load available heap flights
    AirportGraph network(database);           // Graph is rebuilt from heap
    network.rebuild(runway);

    int choice, key;
    string source, destination;

    do {
        cout << "\n-- AIRPORT MANAGEMENT SYSTEM --\n"
            << "\n A. Runway Management System (Max-Heap)\n"
            << "1. Add Master Flight to BST\n"
            << "2. Register Existing BST Flight in Heap\n"
            << "3. View Next Flight\n"
            << "4. Clear Flight for Takeoff\n"
            << "5. Declare Emergency\n"
            << "6. Report Flight Delay\n"
            << "7. Display Departure Board\n"
            << "\n B. Flight Management System (BST)\n"
            << "8. Search Flight\n"
            << "9. Display All Flight IDs\n"
            << "10. Show ETA\n"
            << "11. Find Cheapest Flight\n"
            << "12. Cancel/Delete Flight\n"
            << "\n C. Airport Network (Graph)\n"
            << "13. Display Network Graph\n"
            << "14. Reachable Airports (BFS)\n"
            << "15. Fewest-Leg Route (BFS)\n"
            << "16. All Routes (DFS)\n"
            << "17. EXIT\n"
            << "Enter Your Choice: ";

        if (!(cin >> choice)) break;
        if (choice == 5 || choice == 6 || choice == 8 || choice == 10 || choice == 12) {
            cout << "Enter the Flight ID: ";
            cin >> key;
        }

        switch (choice) {
        case 1:
            database.registerMasterFlight();
            break;
        case 2:
            runway.Register();
            network.rebuild(runway);
            break;
        case 3:
            runway.viewnextflight();
            break;
        case 4:
            runway.clearflight();
            network.rebuild(runway);
            break;
        case 5:
            runway.declareEmergency(key);
            break;
        case 6:
            runway.reportdelay(key);
            break;
        case 7:
            runway.displaydepartureboard();
            break;
        case 8:
            database.searchFlight(key);
            break;
        case 9:
            database.displayAllFlights();
            break;
        case 10:
            database.showETA(key);
            break;
        case 11:
            database.cheapestFlight();
            break;
        case 12:
            runway.removeFromHeap(key);
            database.deleteFlight(key);
            network.rebuild(runway);
            break;
        case 13:
            network.displayNetwork();
            break;
        case 14:
            cout << "Enter source airport: ";
            cin >> source;
            network.reachableAirports(source);
            break;
        case 15:
            cout << "Enter source airport: ";
            cin >> source;
            cout << "Enter destination airport: ";
            cin >> destination;
            network.fewestLegRoute(source, destination);
            break;
        case 16:
            cout << "Enter source airport: ";
            cin >> source;
            cout << "Enter destination airport: ";
            cin >> destination;
            network.allRoutes(source, destination);
            break;
        case 17:
            cout << "Exiting the program." << endl;
            break;
        default:
            cout << "Invalid Choice." << endl;
        }
    } while (choice != 17);

    return 0;
}
