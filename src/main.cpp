#include "CampusCompass.h"
#include <iostream>
#include <sstream>
using namespace std;

int main() {
    // initialize your main project object
    CampusCompass compass;

    // ingest CSV data
    compass.ParseCSV("data/edges.csv", "data/classes.csv");

    // the below is example code for parsing commandline input
    int no_of_lines;
    string command;
    cin >> no_of_lines;
    cin.ignore();

    for (int i = 0; i < no_of_lines; i++) {
        getline(cin, command);

        //get command type
        stringstream ss(command);
        string commandType;
        ss >> commandType;

        //parse command and handle output
        if (compass.ParseCommand(command)) {
            if (commandType == "insert" ||
                commandType == "remove" ||
                commandType == "dropClass" ||
                commandType == "replaceClass" ||
                commandType == "toggleEdgesClosure" ||
                commandType == "isConnected") {
                cout << "successful" << endl;
            }
        } else {
            cout << "unsuccessful" << endl;
        }
    }
}