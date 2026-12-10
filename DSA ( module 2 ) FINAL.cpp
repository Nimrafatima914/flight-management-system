#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
using namespace std;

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
    string file = "runway.txt";

public:
    Runwaymanagementsystem() {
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

    bool equalsIgnoreCase(string a, string b) {  // compares two strings ( EMERGENCY and emergency = true)
        if (a.length() != b.length()) {
            return false;
        }
        for (int i = 0; i < a.length(); i++) {
            if (tolower(a[i]) != tolower(b[i])) {
                return false;
            }
        }
        return true;
    }

    int flightpriority(string stat, int delay) { // calculating flight priority

        if (equalsIgnoreCase(stat, "scheduled")) {
            return 100 + delay;
        }
        else if (equalsIgnoreCase(stat, "delayed")) {
            return 200 + delay;
        }
        else if (equalsIgnoreCase(stat, "emergency")) {
            return 300 + delay;
        }
        else {
            cout << "Invalid Status Entered" << endl;
            return 0;
        }
    }

    void Register() { // register a flight in the runway priority queue

        if (total >= 100) {
            cout << "there is no more capacity." << endl;
            return;
        }
        record* temp = new record();
        //int id;
        cout << "Enter Flight ID: ";
        cin >> temp->flightID;
        if (searchflight(temp->flightID) != nullptr) {
            cout << "Flight ID Already Exists." << endl;
            delete temp;
            return;
        }
       /*cout << "Enter Source: ";
        cin >> temp->source;
        cout << "Enter Destination: ";
        cin >> temp->destination;
        cout << "Enter Airline: ";
        cin >> temp->airline;*/
        cout << "Enter Departure Time:" << endl;
        temp->departuretime = inputTime();
        cout << "Enter Flight Duration:" << endl;
       temp->flightduration = inputTime();
        temp->arrivaltime = (temp->departuretime + temp->flightduration) % 1440;
       // cout << "Enter Ticket Price: ";
       // cin >> temp->ticketprice;
        temp->status = "scheduled";
        temp->delayedminutes = 0;
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        insert(temp);
        saveToFile();
        cout << "Flight has been successfully registered." << endl;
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
     

    void clearflight() {  // clear flight

        if (total == 0) {
            cout << "No Flights Registered." << endl;
            return;
        }

        record* temp = flights[1];
        cout << "\n -- FLIGHT CLEARED FOR TAKEOFF --" << endl;
        cout << "Flight ID: " << temp->flightID << endl;
        cout << "Priority Score: " << temp->priorityscore << endl;
        flights[1] = flights[total];
        flights[total] = nullptr;
        total--;
        if (total > 0) {
            heapify(flights, 1, total);
        }
        delete temp;
        saveToFile();
        cout << "Flight has been successfully Cleared" << endl;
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
        if (equalsIgnoreCase(temp->status, "emergency")) {

            cout << "Flight has Already been Declared as Emergency" << endl;
            return;
        }
        temp->status = "emergency";
        temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }
        while (i > 1 && flights[i]->priorityscore > flights[i / 2]->priorityscore) {
            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;
            i = i / 2;
        }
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

        if (equalsIgnoreCase(temp->status, "emergency")) {
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
        }
        else {
            temp->status = "delayed";

            temp->priorityscore =  flightpriority(temp->status, temp->delayedminutes);
        }

        int i = 1;

        while (i <= total && flights[i] != temp) {
            i++;
        }

        while (i > 1 && flights[i]->priorityscore > flights[i / 2]->priorityscore) {

            record* temp2 = flights[i];
            flights[i] = flights[i / 2];
            flights[i / 2] = temp2;

            i = i / 2;
        }

        saveToFile();

        cout << "Delay has been successfully uploaded." << endl;
    }

    int getTotalFlights() {
        return total;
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
        for (int i = 1; i <= total; i++) {
            outFile << flights[i]->flightID << " ";
            saveTime(outFile, flights[i]->departuretime);
            outFile << " ";
            saveTime(outFile, flights[i]->arrivaltime);
            outFile << " ";
            saveTime(outFile, flights[i]->flightduration);
            outFile << " ";
            outFile << flights[i]->delayedminutes << " ";
            outFile << flights[i]->status << endl;
        }
        outFile.close();
    }

    void loadFromFile() {

        ifstream inFile(file);

        if (!inFile) {
            cout << "File could not be opened." << endl;
            return;
        }
        int id, departureHours, departureMinutes;
        int arrivalHours, arrivalMinutes;
        int durationHours, durationMinutes;
        int delay;
        char colon1, colon2, colon3;
        string status;

        while (inFile >> id >> departureHours >> colon1 >> departureMinutes >> arrivalHours >> colon2 >> arrivalMinutes
            >> durationHours >> colon3 >> durationMinutes >> delay >> status) {

            if (total >= 100) {
                break;
            }
            if (colon1 != ':' || colon2 != ':' || colon3 != ':') {
                cout << "Invalid time format in file." << endl;
                break;
            }
            if (searchflight(id) != nullptr) {
                continue;
            }
            record* temp = new record();
            temp->flightID = id;
            temp->departuretime =  departureHours * 60 + departureMinutes;
            temp->arrivaltime = arrivalHours * 60 + arrivalMinutes;
            temp->flightduration =  durationHours * 60 + durationMinutes;
            temp->delayedminutes = delay;
            temp->status = status;
            temp->priorityscore = flightpriority(temp->status, temp->delayedminutes);
            flights[++total] = temp;
        }
        inFile.close();
        int heapsize;
        buildheap(flights, total, heapsize);
        cout << total << " flights loaded successfully." << endl;
    }

};

int main() {

    Runwaymanagementsystem runway;
    int choice, key;

    do {

        cout << "-- AIRPORT RUNWAY MANAGEMENT --" << endl

            << "1. Register Flight\n"
            << "2. View Next Flight\n"
            << "3. Clear Flight for Takeoff\n"
            << "4. Declare Emergency\n"
            << "5. Report Flight Delay\n"
            << "6. Display Departure Board\n"
            << "7. EXIT\n"

            << "Enter Your Choice: \n";

        cin >> choice;

        switch (choice) {

        case 1:

            runway.Register();
            break;

        case 2:

            runway.viewnextflight();
            break;

        case 3:

            runway.clearflight();
            break;

        case 4:

            if (runway.getTotalFlights() == 0) {
                cout << "There are no flights registered." << endl;
                break;
            }

            cout << "Enter the Flight ID: ";
            cin >> key;
            runway.declareEmergency(key);
            break;

        case 5:

            if (runway.getTotalFlights() == 0) {
                cout << "There are no flights registered." << endl;
                break;
            }

            cout << "Enter the Flight ID: ";
            cin >> key;

            runway.reportdelay(key);
            break;

        case 6:

            runway.displaydepartureboard();
            break;
             
        case 7:

            cout << "Exiting the program";
            break;

        default:

            cout << "Invalid Choice!!" << endl;
        }

    } while (choice != 7);

    return 0;
}
