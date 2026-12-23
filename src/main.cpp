// Blood Donor Availability and Retrieval System
// Open this file in Dev-C++ and press F11.
#include "Benchmark.h"

// The same donors are kept in all three structures
DynamicArray* arr = new DynamicArray;
LinkedList* lst = new LinkedList;
BST* tree = new BST;
int active = 0;              // 0 = array, 1 = list, 2 = tree
bool changed = false;        // unsaved edits
const string SAVE_FILE = "data_scripts/donors_saved.csv";

string ask(string message) {
    string text;
    cout << message;
    if (!getline(cin, text)) exit(0);
    return text;
}

// Returns 0 if the text is not a number
int askNumber(string message) { return atoi(ask(message).c_str()); }

// Asks until the answer is valid. Enter keeps the old value, if there is one.
string askText(string message, string old = "") {
    while (true) {
        string text = ask(message);
        if (text == "") text = old;
        if (text != "" && text.find(',') == string::npos) return text;
        cout << "Required, and commas are not allowed.\n";
    }
}

string askGroup(string message, string old = "") {
    while (true) {
        string group = upper(askText(message, old));
        if (isGroup(group)) return group;
        cout << "Use O- O+ A- A+ B- B+ AB- AB+\n";
    }
}

string askDate(string old = "") {
    while (true) {
        string d = askText("Last donation (YYYY-MM-DD): ", old);
        if (d.length() == 10 && d[4] == '-' && d[7] == '-') {
            int month = atoi(d.substr(5, 2).c_str()), day = atoi(d.substr(8, 2).c_str());
            if (atoi(d.c_str()) > 1900 && month >= 1 && month <= 12 && day >= 1 && day <= 31)
                return d;
        }
        cout << "Invalid date.\n";
    }
}

Donor* findDonor(int id) {
    if (active == 0) return arr->search(id);
    if (active == 1) return lst->search(id);
    return tree->search(id);
}

void display(Filter f) {
    Pager p;
    if (active == 0) arr->show(f, p);
    else if (active == 1) lst->show(f, p);
    else tree->show(f, p);
    cout << "Total matching donors: " << p.count << endl;
}

// Asks for all details. "d" holds the old values when updating.
void fillDetails(Donor& d) {
    d.name = askText("Name: ", d.name);
    d.bloodGroup = askGroup("Blood group: ", d.bloodGroup);
    d.city = askText("City: ", d.city);
    d.contact = askText("Contact ID: ", d.contact);
    string answer = upper(askText("Available (Y/N): ", d.available ? "Y" : "N"));
    d.available = (answer == "Y");
    d.lastDonation = askDate(d.lastDonation);
}

void addDonor() {
    Donor d;
    d.available = false;
    d.id = askNumber("New ID (odd numbers are free): ");
    if (d.id <= 0 || findDonor(d.id) != NULL) {
        cout << "Invalid or existing ID.\n";
        return;
    }
    fillDetails(d);
    arr->insert(d);
    lst->insert(d);
    tree->insert(d);
    changed = true;
    cout << "Added.\n";
}

void updateDonor() {
    Donor* found = findDonor(askNumber("ID: "));
    if (found == NULL) { cout << "Not found.\n"; return; }
    Donor d = *found;
    printDonor(d);
    cout << "Press Enter to keep a value.\n";
    fillDetails(d);
    arr->update(d);
    lst->update(d);
    tree->update(d);
    changed = true;
    cout << "Updated.\n";
}

void deleteDonor() {
    int id = askNumber("ID: ");
    if (!tree->remove(id)) { cout << "Not found.\n"; return; }
    arr->remove(id);
    lst->remove(id);
    changed = true;
    cout << "Deleted.\n";
}

void compare() {
    int id = askNumber("ID to search for: ");
    int chosen = active;
    for (active = 0; active < 3; active++) {
        double start = now();
        int found = 0;
        for (int i = 0; i < 100; i++) found += findDonor(id) != NULL;
        cout << NAMES[active] << ": 100 searches took " << now() - start << " ms"
             << (found ? "" : " (ID not found)") << endl;
    }
    active = chosen;
    cout << "BST height: " << tree->height() << endl;
}

// Replaces the current records with those in the file
bool loadData(string fileName) {
    int n = 0;
    Donor* data = readCSV(fileName, n);
    if (data == NULL) {
        cout << "Cannot open " << fileName << ".\n";
        return false;                      // old records are kept
    }
    delete arr;
    delete lst;
    delete tree;
    arr = new DynamicArray;
    lst = new LinkedList;
    tree = new BST;
    double start = now();
    int duplicates = 0;
    for (int i = 0; i < n; i++) {
        if (tree->insert(data[i])) {    // the tree spots duplicate IDs quickly
            arr->add(data[i]);
            lst->add(data[i]);
        } else {
            duplicates++;
        }
    }
    delete[] data;
    changed = false;
    cout << "Loaded " << tree->count() << " donors from " << fileName << " in "
         << now() - start << " ms (" << duplicates << " duplicates skipped).\n";
    return true;
}

void saveData() {
    ofstream file(projectPath(SAVE_FILE));
    file << HEADER << '\n';
    for (int i = 0; i < arr->count(); i++) file << toLine(arr->at(i)) << '\n';
    file.close();
    if (file) changed = false;
    cout << (file ? "Saved.\n" : "Save failed.\n");
}

void offerSave() {
    if (changed && upper(ask("Save changes (Y/N)? ")) == "Y") saveData();
}

void chooseDataset() {
    const string files[5] = {"sample_donors", "donors_10000", "donors_25000",
                             "donors_50000", "donors_100000"};
    int c = askNumber("1. Sample (20)  2. 10k  3. 25k  4. 50k  5. 100k  "
                      "6. Saved file  7. Other CSV: ");
    if (c < 1 || c > 7) { cout << "Cancelled.\n"; return; }
    offerSave();
    if (c <= 5) loadData("data_scripts/" + files[c - 1] + ".csv");
    else if (c == 6) loadData(SAVE_FILE);
    else loadData(askText("CSV path from the project folder: "));
}

void searchById() {
    int id = askNumber("ID: ");
    double start = now();
    Donor* d = findDonor(id);
    double ms = now() - start;
    if (d != NULL) printDonor(*d);
    else cout << "Not found.\n";
    cout << "Search time: " << ms << " ms\n";
}

int main(int argc, char* argv[]) {
    string mode = argc > 1 ? argv[1] : "";
    if (mode == "--benchmark") { runBenchmark(); return 0; }
    if (mode == "--generate") return generateAll() ? 0 : 1;

    cout << "=== Blood Donor Availability and Retrieval System ===\n";
    // Start with the saved file if there is one; option 1 loads any other
    loadData(ifstream(projectPath(SAVE_FILE)) ? SAVE_FILE : "data_scripts/donors_100000.csv");
    int choice = -1;

    while (choice != 0) {
        cout << "\n=== Records: " << tree->count() << " | Using: " << NAMES[active] << " ===\n"
             << "Dataset      1. Load dataset      2. Generate datasets\n"
             << "Records      3. Add               4. Search by ID\n"
             << "             5. Update            6. Delete\n"
             << "Queries      7. By blood group    8. By city\n"
             << "             9. Compatible       10. Display all\n"
             << "            11. Display available\n"
             << "Performance 12. Select structure 13. Compare searches\n"
             << "            14. Run benchmark (10,000 mixed ops, exports CSV)\n"
             << "File        15. Save              0. Exit\n";
        string text = ask("Choice: ");
        choice = atoi(text.c_str());
        if (choice == 0 && text != "0") choice = -1;   // blank or letters
        Filter f;

        switch (choice) {
        case 1: chooseDataset(); break;
        case 2: cout << (generateAll() ? "Datasets generated.\n" : "Failed.\n"); break;
        case 3: addDonor(); break;
        case 4: searchById(); break;
        case 5: updateDonor(); break;
        case 6: deleteDonor(); break;
        case 7: f.group = askGroup("Blood group: "); display(f); break;
        case 8: f.city = upper(askText("City: ")); display(f); break;
        case 9:
            f.patient = askGroup("Patient's blood group: ");
            f.city = upper(ask("City (Enter for any): "));
            f.availableOnly = true;
            display(f);
            cout << "A hospital must still test and crossmatch.\n";
            break;
        case 10: display(f); break;
        case 11: f.availableOnly = true; display(f); break;
        case 12: {
            int c = askNumber("1. Array  2. Linked List  3. BST: ");
            if (c >= 1 && c <= 3) active = c - 1;
            break;
        }
        case 13: compare(); break;
        case 14: runBenchmark(); break;
        case 15: saveData(); break;
        case 0: break;
        default: cout << "Choose 0 to 15.\n";
        }
    }
    offerSave();
    delete arr;
    delete lst;
    delete tree;
    return 0;
}
