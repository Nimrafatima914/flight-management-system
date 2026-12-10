#include<iostream>
#include<string>
#include<fstream>
using namespace std;

struct flightRecord {
    string source, destination, airline, status;
    int flightID, departureTime, flightDuration, ticketPrice, delayHours = 0;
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
                root->delayHours = temp->delayHours;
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
        return calculateArrival(flight) + (flight->delayHours * 60);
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
        file << root->delayHours << endl;
        saveRecords(file, root->right);
    }

    void findCheapest(flightRecord* root, flightRecord*& expensive) {
        if (root == nullptr) {
            return;
        }
        if (expensive == nullptr || root->ticketPrice > expensive->ticketPrice) {
            expensive = root;
        }
        findCheapest(root->left, expensive);
        findCheapest(root->right, expensive);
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


    void saveToFile() {  // saving to file
        ofstream file("flights.txt");

        if (!file) {
            cout << "Unable to save flights!" << endl;
            return;
        }

        saveRecords(file, root);
        file.close();

        cout << "Flights saved successfully!" << endl;
    }

    void addFlight() {
        flightRecord* flight = new flightRecord;

        cout << "Enter Flight ID: ";
        cin >> flight->flightID;

        if (searchflight(root, flight->flightID) != nullptr) {
            cout << "Flight ID already exists!" << endl;
            delete flight;
            return;
        }

        cin.ignore();

        // cout << "Enter Source: ";
        // getline(cin, flight->source);
        // cout << "Enter Destination: ";
        // getline(cin, flight->destination);
        // cout << "Enter Airline: ";
        // getline(cin, flight->airline);

        cout << "Enter Departure Time:" << endl;
        flight->departureTime = inputTime();

        cout << "Enter Flight Duration:" << endl;
        flight->flightDuration = inputTime();

        cout << "Enter Ticket Price: ";
        cin >> flight->ticketPrice;

        flight->delayHours = 0;
        flight->status = "SCHEDULED";

        root = addflight(root, flight);
        noOfFlights++;

        cout << "\nFlight added successfully!" << endl;
        cout << "Calculated Arrival Time: ";
        displayTime(calculateArrival(flight));

        saveToFile();
    }

    void deleteFlight(int flightID) {
        if (searchflight(root, flightID) == nullptr) {
            cout << "Flight not found!" << endl;
            return;
        }

        root = deleteflight(root, flightID);
        noOfFlights--;

        cout << "Flight deleted successfully!" << endl;

        saveToFile();
    }

    void searchFlight(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight != nullptr) {
            displayOneFlight(flight);
        }
        else {
            cout << "Flight not found!" << endl;
        }
    }

    void displayAllFlights() {
        if (root == nullptr) {
            cout << "No flights available!" << endl;
            return;
        }

        bool first = true;

        cout << "\n===== ALL FLIGHT IDs =====" << endl;
        displayFlightIDs(root, first);
        cout << endl;
    }

    void updateStatus(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight == nullptr) {
            cout << "Flight not found!" << endl;
            return;
        }

        int choice;

        cout << "\n -- UPDATE ETA --" << endl;
        cout << "1. Cancelled" << endl;
        cout << "2. Delayed" << endl;
        cout << "3. Early" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            root = deleteflight(root, flightID);
            noOfFlights--;
            cout << "Flight cancelled and deleted successfully!" << endl;
            saveToFile();
            return;
        }
        else if (choice == 2) {
            int hours;
            cout << "Enter delay in hours: ";
            cin >> hours;
            if (hours <= 0) {
                cout << "Invalid delay!" << endl;
                return;
            }
            flight->status = "DELAYED";
            flight->delayHours = hours;
        }
        else if (choice == 3) {
            int hours;
            cout << "Enter early in hours: ";
            cin >> hours;
            if (hours <= 0) {
                cout << "Invalid early time!" << endl;
                return;
            }
            flight->status = "EARLY";
            flight->delayHours = -hours;
        }
        else {
            cout << "Invalid choice!" << endl;
            return;
        }
        if (flight->status != "CANCELLED") {
            cout << "Updated ETA: ";
            displayTime(calculateETA(flight));
        }
        saveToFile();
    }

    void showETA(int flightID) {
        flightRecord* flight = searchflight(root, flightID);

        if (flight == nullptr) {
            cout << "Flight not found!" << endl;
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
            cout << "Delay: " << flight->delayHours << " hours" << endl;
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

int main() {
    flightManagementSystem system;
    int choice, flightID;

    do {
        cout << "\n--- FLIGHT MANAGEMENT SYSTEM ---" << endl;
        cout << "1. Add Flight" << endl;
        cout << "2. Delete Flight" << endl;
        cout << "3. Search Flight" << endl;
        cout << "4. Display All Flights" << endl;
        cout << "5. Calculate ETA" << endl;
        cout << "6. Find Cheapest Flight" << endl;
        cout << "7. Update ETA" << endl;
        cout << "8. Save and Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            system.addFlight();
            break;

        case 2:
            cout << "Enter Flight ID: ";
            cin >> flightID;
            system.deleteFlight(flightID);
            break;

        case 3:
            cout << "Enter Flight ID: ";
            cin >> flightID;
            system.searchFlight(flightID);
            break;

        case 4:
            system.displayAllFlights();
            break;

        case 5:
            cout << "Enter Flight ID: ";
            cin >> flightID;
            system.showETA(flightID);
            break;

        case 6:
            system.cheapestFlight();
            break;

        case 7:
            cout << "Enter Flight ID: ";
            cin >> flightID;
            system.updateStatus(flightID);
            break;

        case 8:
            system.saveToFile();
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 8);

    return 0;
}
