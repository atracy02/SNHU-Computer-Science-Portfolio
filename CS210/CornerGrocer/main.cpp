
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

using namespace std;

// Manages grocery item frequencies and file operations.
class GroceryTracker {
private:
    map<string, int> itemFrequencies;
    string inputFileName;

    // Reads the grocery items and counts each occurrence.
    bool loadItems() {
        ifstream inputFile(inputFileName);

        if (!inputFile.is_open()) {
            cerr << "Error: Could not open " << inputFileName << endl;
            return false;
        }

        string item;
        while (inputFile >> item) {
            itemFrequencies[item]++;
        }

        inputFile.close();
        return true;
    }

    // Creates a backup of all item frequencies.
    bool saveFrequencies() {
        ofstream outputFile("frequency.dat");

        if (!outputFile.is_open()) {
            cerr << "Error: Could not create frequency.dat" << endl;
            return false;
        }

        for (const auto& item : itemFrequencies) {
            outputFile << item.first << " " << item.second << endl;
        }

        outputFile.close();
        return true;
    }

public:
    // Initializes the tracker and creates the backup.
    GroceryTracker(const string& fileName) {
        inputFileName = fileName;

        if (loadItems()) {
            if (saveFrequencies()) {
                cout << "Grocery data loaded successfully." << endl;
                cout << "Backup saved to frequency.dat." << endl;
            }
        }
    }

    // Displays the frequency of a selected grocery item.
    void findItem() const {
        string item;
        cout << "Enter the item to search for: ";
        cin >> item;

        auto result = itemFrequencies.find(item);

        if (result != itemFrequencies.end()) {
            cout << item << " appears "
                 << result->second << " time(s)." << endl;
        }
        else {
            cout << item << " was not found." << endl;
        }
    }

    // Displays every item and its frequency.
    void printFrequencies() const {
        cout << "\nItem Frequencies" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " " << item.second << endl;
        }
    }

    // Displays a histogram using asterisks.
    void printHistogram() const {
        cout << "\nGrocery Item Histogram" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " ";

            for (int i = 0; i < item.second; i++) {
                cout << "*";
            }

            cout << endl;
        }
    }
};

int main() {
    GroceryTracker tracker("CS210_Project_Three_Input_File.txt");

    int choice = 0;

    do {
        cout << "\n===== Corner Grocer =====" << endl;
        cout << "1. Search for an item" << endl;
        cout << "2. Display all item frequencies" << endl;
        cout << "3. Display histogram" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number from 1 to 4."
                 << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            tracker.findItem();
            break;
        case 2:
            tracker.printFrequencies();
            break;
        case 3:
            tracker.printHistogram();
            break;
        case 4:
            cout << "Thank you for using Corner Grocer!" << endl;
            break;
        default:
            cout << "Invalid choice. Please select 1, 2, 3, or 4."
                 << endl;
        }
    } while (choice != 4);

    return 0;
}
