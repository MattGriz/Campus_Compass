#include "CampusCompass.h"
#include <regex>
#include <iostream>
#include <climits>
#include <algorithm>
using namespace std;

CampusCompass::CampusCompass() {} //constructor

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    // return boolean based on whether parsing was successful or not
    ifstream file(edges_filepath);
    if (!file.is_open()) return false;

    //parse the edges file
    string line;
    int count = 0;
    while (getline(file,line)) {
        //skip the first line
        if (count == 0) {
            count++;
            continue;
        }
        
        //parse line by line
        stringstream ss(line);
        string from_str, to_str, weight_str;

        getline(ss, from_str, ',');
        getline(ss, to_str, ',');
        for (int i = 0; i < 3; i++) {
            getline(ss, weight_str, ',');
        }

        graph.addEdge(stoi(from_str), stoi(to_str), stoi(weight_str));
    }

    //NOW parse the classes file!!!
    file.close();
    file.open(classes_filepath);
    if (!file.is_open()) return false;

    //parse the classes file
    count = 0;
    while (getline(file,line)) {
        //skip the first line
        if (count == 0) {
            count++;
            continue;
        }
        
        //parse line by line
        stringstream ss(line);
        string class_str, locationID_str, time_str;
        int time1, time2;
        vector<int> values;

        getline(ss, class_str, ',');
        getline(ss, locationID_str, ',');
        values.push_back(stoi(locationID_str));

        //get the appropriate times, stoi and hour to minutes
        getline(ss, time_str, ':');
        time1 = stoi(time_str) * 60;
        getline(ss, time_str, ',');
        time1 += stoi(time_str);
        getline(ss, time_str, ':');
        time2 = stoi(time_str) * 60;
        getline(ss, time_str, ',');
        time2 += stoi(time_str);
        values.push_back(time1);
        values.push_back(time2);

        //add the elements to the classLocations map 
        classLocations[class_str] = values;
    }

    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    //get command type
    stringstream ss(command);
    string commandType;
    ss >> commandType;

    //regex parsing rules
    static const regex namePattern("[a-zA-Z ]+");
    static const regex UFIDPattern("[0-9]{8}");
    static const regex classPattern("[A-Z]{3}[0-9]{4}");

    //check commandType and handle all command logic
    if (commandType == "insert") {
        string name, UFID, residenceID, num, course;
        set<string> courses;
        
        //extract name and remaining arguments
        ss >> ws;
        if (ss.get() != '"') return false;
        if (!getline(ss, name, '"')) return false;
        if (!(ss >> UFID >> residenceID >> num)) return false;

        //validate name and UFID
        if (!regex_match(name, namePattern) || !regex_match(UFID, UFIDPattern)) return false;

        //check uniquesness name and UFID
        if (students.find(UFID) != students.end()) return false;

        //check number of classes
        if (stoi(num) < 1 || stoi(num) > 6) return false;

        //validate class codes
        for (int i = 0; i < stoi(num); i++) {
            if (!(ss >> course)) return false;
            if (!regex_match(course, classPattern)) return false;

            //check if class exists
            if (classLocations.find(course) == classLocations.end()) return false;

            //check for duplicate classes
            if (courses.find(course) != courses.end()) return false;

            courses.insert(course);
        }

        //check for extra arguments
        if (ss >> course) return false;

        //make student object 
        Student stud;
        stud.name = name;
        stud.UFID = UFID;
        stud.residenceID = stoi(residenceID);
        stud.classes = courses;
        students[UFID] = stud;

    } else if (commandType == "removeClass") { 
        string course, extra;
        int counter = 0;
        if(!(ss >> course)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //validate course
        if (!regex_match(course, classPattern)) return false; 
        
        //check if course exists
        if(classLocations.find(course) == classLocations.end()) return false;

        for (auto stud = students.begin(); stud != students.end();) {
            if (stud->second.classes.find(course) != stud->second.classes.end()) {
                stud->second.classes.erase(course);
                counter++;
                if (stud->second.classes.size() == 0) {
                    stud = students.erase(stud);
                    continue;
                }
            }
            stud++;
        }

        if (counter == 0) return false;

        cout << counter << endl;
        return true;

    } else if (commandType == "remove") {
        string UFID, extra;
        if (!(ss >> UFID)) return false;

        //validate UFID
        if (!regex_match(UFID, UFIDPattern)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //check to see if UFID is there then erase
        if(students.find(UFID) == students.end()) return false;
        students.erase(UFID);
        return true;

    } else if (commandType == "dropClass") { 
        string UFID, course, extra;
        if(!(ss >> UFID >> course)) return false;

        //validate UFID and course code
        if (!regex_match(UFID, UFIDPattern)) return false;
        if (!regex_match(course, classPattern)) return false;  

        //check for extra arguments
        if (ss >> extra) return false;

        //check if student exists
        if(students.find(UFID) == students.end()) return false;

        //check if course exists
        if(classLocations.find(course) == classLocations.end()) return false;

        //check if student has the course
        if (students[UFID].classes.find(course) == students[UFID].classes.end()) return false;

        //remove course and check size
        students[UFID].classes.erase(course);
        if (students[UFID].classes.size() == 0) {
            students.erase(UFID);
        }

        return true;

    } else if (commandType == "replaceClass") { 
        string UFID, course1, course2, extra;
        if(!(ss >> UFID >> course1 >> course2)) return false;

        //validate UFID and course codes
        if (!regex_match(UFID, UFIDPattern)) return false;
        if (!regex_match(course1, classPattern)) return false;  
        if (!regex_match(course2, classPattern)) return false;  

        //check for extra arguments
        if (ss >> extra) return false;

        //check if student exists
        if(students.find(UFID) == students.end()) return false;

        //check if student is not in course1 or is already in course2
        if(students[UFID].classes.find(course1) == students[UFID].classes.end()) return false;
        if(students[UFID].classes.find(course2) != students[UFID].classes.end()) return false;


        //check if courses exists
        if(classLocations.find(course2) == classLocations.end()) return false;

        //replace course1 with course2
        students[UFID].classes.erase(course1);
        students[UFID].classes.insert(course2);

        return true;

    } else if (commandType == "toggleEdgesClosure") { 
        string extra;
        int num, from, to;
        vector<pair<int,int>> nums;
        if (!(ss >> num) || num < 0) return false;

        //validate all nums first
        for (int i = 0; i < num; i++) {
            //validate courses
            if(!(ss >> from >> to)) return false;
            nums.push_back({from, to});
        }

        //check for extra arguments
        if (ss >> extra) return false;

        //now iterate through elements
        for (auto x : nums) {
            graph.toggleEdge(x.first, x.second);
        }

        return true;

    } else if (commandType == "checkEdgeStatus") { 
        int from, to;
        string extra;
        if(!(ss >> from >> to)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //check edgew status
        graph.checkEdgeStatus(from, to);

        return true;

    } else if (commandType == "isConnected") {
        int from, to;
        string extra;
        bool is_valid = true;
        if(!(ss >> from >> to)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //check if edhe is connected
        is_valid = graph.isConnected(from, to);

        return is_valid;

    } else if (commandType == "printShortestEdges") { 
        string ID, extra;
        if(!(ss >> ID)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //get starting location for Dijkstras/ initialize results
        int start = students[ID].residenceID;
        unordered_map<int, int> results;
        unordered_map<int, int> predecessors;

        // run dijkstras
        results = graph.dijkstraSearch(start, predecessors);

        //print header
        cout << "Time For Shortest Edges: " << students[ID].name << endl;

        //iterate through student's classes
        for (const auto& course : students[ID].classes) {
            //get class location ID
            int location = classLocations[course][0];

            //print class names and values
            if (results.find(location) != results.end() &&
                results[location] != INT_MAX) {
                cout << course << ": " << results[location] << endl;
            } else {
                cout << course << ": " << -1 << endl;
            }
        }

        return true;

    } else if (commandType == "printStudentZone") { 
        string ID, extra;
        if (!(ss >> ID)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //check if student exists
        if (students.find(ID) == students.end()) return false;

        //get starting location
        int start = students[ID].residenceID;
        vector<int> locations;

        //get all class location IDs
        for (const auto& course : students[ID].classes) {
            locations.push_back(classLocations[course][0]);
        }

        //calculate student zone cost
        int cost = graph.studentZone(start, locations);

        //print result
        cout << "Student Zone Cost For " << students[ID].name << ": " << cost << endl;

        return true;

    } else if (commandType == "verifySchedule") { 
        string ID, extra;
        if (!(ss >> ID)) return false;

        //check for extra arguments
        if (ss >> extra) return false;

        //check if student exists
        if (students.find(ID) == students.end()) return false;

        //check if student has enough classes
        if (students[ID].classes.size() < 2) return false;

        //create vector of student's classes
        vector<string> courses(students[ID].classes.begin(), students[ID].classes.end());

        //sort classes by start time
        sort(courses.begin(), courses.end(),[&](const string& a, const string& b) { return classLocations.at(a)[1] < classLocations.at(b)[1];});

        //print header
        cout << "Schedule Check for " << students[ID].name << ":" << endl;

        //iterate through consecutive classes
        for (size_t i = 0; i + 1 < courses.size(); i++) {
            string course1 = courses[i];
            string course2 = courses[i + 1];

            //get class locations
            int from = classLocations[course1][0];
            int to = classLocations[course2][0];

            //calculate time between classes
            int timeGap = classLocations[course2][1] - classLocations[course1][2];

            //run dijkstras
            unordered_map<int, int> predecessors;
            unordered_map<int, int> results;
            results = graph.dijkstraSearch(from, predecessors);

            //print results
            cout << course1 << " - " << course2 << ": ";

            //check if student can reach next class in time - I am so done with coding :(
            if (results.find(to) != results.end() &&
                results[to] != INT_MAX &&
                results[to] <= timeGap) {
                cout << "successful" << endl;
            } else {
                cout << "unsuccessful" << endl;
            }
        }

        return true;

    } else {
        return false;
    }
    return true;
}
