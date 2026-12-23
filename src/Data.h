#pragma once
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <random>
#include <algorithm>
#include "Donor.h"

const string HEADER = "id,name,bloodGroup,city,contact,available,lastDonation";

// The data folders are here, or one level up when run from src
string projectPath(const string& name) {
    return ifstream("data_scripts/README.txt") ? name : "../" + name;
}

// Returns false if the line is damaged
bool readLine(const string& line, Donor& d) {
    stringstream ss(line);
    string id, available;
    getline(ss, id, ',');
    getline(ss, d.name, ',');
    getline(ss, d.bloodGroup, ',');
    getline(ss, d.city, ',');
    getline(ss, d.contact, ',');
    getline(ss, available, ',');
    getline(ss, d.lastDonation, ',');
    if (!d.lastDonation.empty() && d.lastDonation.back() == '\r')
        d.lastDonation.pop_back();
    d.id = atoi(id.c_str());
    d.available = (available == "Yes");
    return d.id > 0 && isGroup(d.bloodGroup) && d.lastDonation.length() == 10;
}

// Reads a CSV file into a new array of exactly the needed size.
// Returns NULL if the file cannot be opened. The caller uses delete[].
Donor* readCSV(const string& fileName, int& count) {
    ifstream file(projectPath(fileName));
    if (!file) return NULL;
    string line;
    int lines = 0;
    while (getline(file, line)) lines++;       // first pass: count

    Donor* records = new Donor[lines + 1];
    file.clear();
    file.seekg(0);
    getline(file, line);                       // skip the heading
    count = 0;
    while (getline(file, line))
        if (readLine(line, records[count])) count++;
    return records;
}

// IDs are the even numbers 2..2*total in random order.
// Odd numbers stay free for new donors.
bool generate(const string& fileName, int total) {
    const string first[10] = {"Ali", "Ahmed", "Sara", "Ayesha", "Bilal",
                              "Hamza", "Fatima", "Usman", "Zainab", "Hina"};
    const string last[8] = {"Khan", "Malik", "Raja", "Sheikh",
                            "Butt", "Qureshi", "Abbasi", "Mughal"};
    const string cities[6] = {"Islamabad", "Rawalpindi", "Lahore",
                              "Karachi", "Peshawar", "Multan"};
    ofstream file(projectPath(fileName));
    if (!file) return false;
    mt19937 random(2026);                      // same seed, same data

    int* ids = new int[total];
    for (int i = 0; i < total; i++) ids[i] = 2 * (i + 1);
    for (int i = total - 1; i > 0; i--)        // shuffle
        swap(ids[i], ids[random() % (i + 1)]);

    file << HEADER << '\n';
    for (int i = 0; i < total; i++) {
        Donor d;
        d.id = ids[i];
        d.name = first[random() % 10] + " " + last[random() % 8];
        d.bloodGroup = GROUPS[random() % 8];
        d.city = cities[random() % 6];
        d.contact = "FC-" + to_string(d.id);
        int month = 1 + random() % 11;         // January to November 2026
        int day = 1 + random() % 28;
        d.lastDonation = "2026-" + string(month < 10 ? "0" : "") + to_string(month)
                       + "-" + (day < 10 ? "0" : "") + to_string(day);
        d.available = month < 9 && random() % 10 < 7;   // recent donors rest
        file << toLine(d) << '\n';
    }
    delete[] ids;
    return true;
}

bool generateAll() {
    return generate("data_scripts/sample_donors.csv", 20)
        && generate("data_scripts/donors_10000.csv", 10000)
        && generate("data_scripts/donors_25000.csv", 25000)
        && generate("data_scripts/donors_50000.csv", 50000)
        && generate("data_scripts/donors_100000.csv", 100000);
}
