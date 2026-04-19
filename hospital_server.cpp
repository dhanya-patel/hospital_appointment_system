// YOUR C++ CODE → Web Server Version
#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <iomanip>
#include <sstream>
using namespace std;

struct Patient {
    string name;
    int age;
    string problem;
    int arrivalTime;
    int position;
};

class HospitalAppointmentSystem {
private:
    queue<Patient> waitingQueue;
    vector<Patient> servedPatients;
    int totalPatients;
    int nextPosition;

public:
    HospitalAppointmentSystem() {
        totalPatients = 0;
        nextPosition = 1;
    }

    string addPatient(string name, int age, string problem) {
        Patient p;
        p.name = name;
        p.age = age;
        p.problem = problem;
        p.arrivalTime = totalPatients + 1;
        p.position = nextPosition++;
        
        waitingQueue.push(p);
        totalPatients++;
        return "SUCCESS: '" + name + "' added at position " + to_string(p.position);
    }

    string serveNextPatient() {
        if (waitingQueue.empty()) {
            return "ERROR: Queue empty";
        }
        Patient served = waitingQueue.front();
        waitingQueue.pop();
        servedPatients.push_back(served);
        return "SUCCESS: Served '" + served.name + "' (" + served.problem + ")";
    }

    string getQueueStatus() {
        stringstream ss;
        if (waitingQueue.empty()) {
            ss << "Queue: EMPTY";
        } else {
            ss << "WAITING QUEUE:\n";
            queue<Patient> temp = waitingQueue;
            int pos = 1;
            while (!temp.empty()) {
                Patient p = temp.front();
                temp.pop();
                ss << pos++ << ". " << p.name << " (" << p.age << ") - " << p.problem << "\n";
            }
        }
        return ss.str();
    }

    string getServedList() {
        stringstream ss;
        if (servedPatients.empty()) {
            ss << "No patients served";
        } else {
            ss << "SERVED:\n";
            for (int i = 0; i < servedPatients.size(); i++) {
                ss << (i+1) << ". " << servedPatients[i].name << "\n";
            }
        }
        return ss.str();
    }

    string getStats() {
        stringstream ss;
        ss << "Total: " << totalPatients << "\n";
        ss << "Waiting: " << waitingQueue.size() << "\n";
        ss << "Served: " << servedPatients.size() << "\n";
        return ss.str();
    }
};

// Simple HTTP-like responses for web demo
string handleRequest(string request) {
    HospitalAppointmentSystem hospital;
    
    if (request.find("ADD:") == 0) {
        size_t pos1 = request.find(":", 4) + 1;
        size_t pos2 = request.find(",", pos1);
        size_t pos3 = request.find(",", pos2 + 1);
        string name = request.substr(pos1, pos2 - pos1);
        int age = stoi(request.substr(pos2 + 1, pos3 - pos2 - 1));
        string problem = request.substr(pos3 + 1);
        return hospital.addPatient(name, age, problem);
    }
    else if (request == "SERVE") return hospital.serveNextPatient();
    else if (request == "QUEUE") return hospital.getQueueStatus();
    else if (request == "SERVED") return hospital.getServedList();
    else if (request == "STATS") return hospital.getStats();
    return "ERROR";
}

int main() {
    cout << "C++ Hospital Server Running..." << endl;
    string request;
    while (getline(cin, request)) {
        string response = handleRequest(request);
        cout << "RESPONSE:" << response << endl;
    }
    return 0;
}