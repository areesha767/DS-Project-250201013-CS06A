#pragma once
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

struct Donor {
    int id;
    string name;
    string bloodGroup;
    string city;
    string contact;
    bool available;
    string lastDonation;      // YYYY-MM-DD
};

const string GROUPS[8] = {"O-", "O+", "A-", "A+", "B-", "B+", "AB-", "AB+"};

string upper(string text) {
    for (size_t i = 0; i < text.length(); i++)
        text[i] = toupper((unsigned char)text[i]);
    return text;
}

bool isGroup(string group) {
    for (int i = 0; i < 8; i++)
        if (GROUPS[i] == group) return true;
    return false;
}

// A donor cannot give A, B or + to a patient who does not have it
bool canDonate(string donor, string patient) {
    if (donor.find('A') != string::npos && patient.find('A') == string::npos) return false;
    if (donor.find('B') != string::npos && patient.find('B') == string::npos) return false;
    if (donor.find('+') != string::npos && patient.find('+') == string::npos) return false;
    return true;
}

string toLine(const Donor& d) {
    return to_string(d.id) + "," + d.name + "," + d.bloodGroup + "," + d.city + "," +
           d.contact + "," + (d.available ? "Yes" : "No") + "," + d.lastDonation;
}

void printDonor(const Donor& d) {
    cout << d.id << " | " << d.name << " | " << d.bloodGroup << " | " << d.city
         << " | " << d.contact << " | " << (d.available ? "Available" : "Not available")
         << " | " << d.lastDonation << endl;
}

// What to show. An empty text means "any".
struct Filter {
    string group;         // exact blood group
    string patient;       // donors compatible with this patient
    string city;          // in capital letters
    bool availableOnly = false;
};

bool matches(const Donor& d, const Filter& f) {
    if (f.group != "" && d.bloodGroup != f.group) return false;
    if (f.patient != "" && !canDonate(d.bloodGroup, f.patient)) return false;
    if (f.city != "" && upper(d.city) != f.city) return false;
    if (f.availableOnly && !d.available) return false;
    return true;
}

// Prints matching donors 20 at a time and counts them
struct Pager {
    int count = 0;
    bool stopped = false;

    void show(const Donor& d) {
        count++;
        if (stopped) return;
        printDonor(d);
        if (count % 20 == 0) {
            string answer;
            cout << "-- Enter for more, q to stop -- ";
            getline(cin, answer);
            stopped = (answer == "q" || !cin);
        }
    }
};
