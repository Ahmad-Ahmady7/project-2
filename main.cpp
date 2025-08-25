#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <queue>
using namespace std;


enum Department {
    CARDIOLOGY,
    NEUROLOGY,
    ORTHOPEDICS,
    PEDIATRICS,
    EMERGENCY,
    GENERAL
};

enum RoomType {
    GENERAL_WARD,
    ICU,
    PRIVATE_ROOM,
    SEMI_PRIVATE
};


class Patient {
private:
    int id;
    string name;
    int age;
    string contact;
    stack<string> medicalHistory;
    queue<string> testQueue;
    bool isAdmitted;
    RoomType roomType;

public:
    Patient(int pid, string n, int a, string c)
        : id(pid), name(n), age(a), contact(c), isAdmitted(false) {}

    void admitPatient(RoomType type) {
        if (!isAdmitted) {
            isAdmitted = true;
            roomType = type;
            cout << "Patient " << name << " admitted to " << getRoomTypeString() << endl;
        } else {
            cout << "Patient " << name << " is already admitted!" << endl;
        }
    }

    void dischargePatient() {
        if (isAdmitted) {
            isAdmitted = false;
            cout << "Patient " << name << " discharged successfully" << endl;
        } else {
            cout << "Patient " << name << " is not currently admitted" << endl;
        }
    }

    void addMedicalRecord(string record) {
        medicalHistory.push(record);
        cout << "Added medical record: " << record << endl;
    }

    void requestTest(string testName) {
        testQueue.push(testName);
        cout << "Test requested: " << testName << " for patient " << name << endl;
    }

    string performTest() {
        if (!testQueue.empty()) {
            string test = testQueue.front();
            testQueue.pop();
            cout << "Performing test: " << test << " for patient " << name << endl;
            return test;
        }
        return "No tests pending";
    }

    void displayHistory() {
        cout << "\nMedical History for " << name << ":" << endl;
        stack<string> temp = medicalHistory;
        while (!temp.empty()) {
            cout << "- " << temp.top() << endl;
            temp.pop();
        }
    }

    int getId() { return id; }
    string getName() { return name; }
    bool getAdmissionStatus() { return isAdmitted; }

    string getRoomTypeString() {
        switch(roomType) {
            case GENERAL_WARD: return "General Ward";
            case ICU: return "ICU";
            case PRIVATE_ROOM: return "Private Room";
            case SEMI_PRIVATE: return "Semi-Private Room";
            default: return "Unknown";
        }
    }
};


class Doctor {
private:
    int id;
    string name;
    Department department;
    queue<int> appointmentQueue;

public:
    Doctor(int did, string n, Department d)
        : id(did), name(n), department(d) {}

    void addAppointment(int patientId) {
        appointmentQueue.push(patientId);
        cout << "Patient ID " << patientId << " added to Dr. " << name << "'s appointment queue" << endl;
    }

    int seePatient() {
        if (!appointmentQueue.empty()) {
            int patientId = appointmentQueue.front();
            appointmentQueue.pop();
            cout << "Dr. " << name << " is seeing patient ID " << patientId << endl;
            return patientId;
        } else {
            cout << "Dr. " << name << " has no patients to see" << endl;
            return -1;
        }
    }

    int getId() { return id; }
    string getName() { return name; }

    string getDepartment() {
        switch(department) {
            case CARDIOLOGY: return "Cardiology";
            case NEUROLOGY: return "Neurology";
            case ORTHOPEDICS: return "Orthopedics";
            case PEDIATRICS: return "Pediatrics";
            case EMERGENCY: return "Emergency";
            case GENERAL: return "General";
            default: return "Unknown";
        }
    }
};


class Hospital {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    queue<int> emergencyQueue;
    int patientCounter;
    int doctorCounter;

public:
    Hospital() : patientCounter(1), doctorCounter(1) {}

    int registerPatient(string name, int age, string contact) {
        patients.emplace_back(patientCounter, name, age, contact);
        cout << "Registered patient " << name << " with ID: " << patientCounter << endl;
        return patientCounter++;
    }

    int addDoctor(string name, Department dept) {
        doctors.emplace_back(doctorCounter, name, dept);
        cout << "Added doctor " << name << " with ID: " << doctorCounter << endl;
        return doctorCounter++;
    }

    void admitPatient(int patientId, RoomType type) {
        for (auto& patient : patients) {
            if (patient.getId() == patientId) {
                patient.admitPatient(type);
                return;
            }
        }
        cout << "Patient ID " << patientId << " not found!" << endl;
    }

    void addEmergency(int patientId) {
        emergencyQueue.push(patientId);
        cout << "Patient ID " << patientId << " added to emergency queue" << endl;
    }

    int handleEmergency() {
        if (!emergencyQueue.empty()) {
            int patientId = emergencyQueue.front();
            emergencyQueue.pop();
            cout << "Handling emergency for patient ID: " << patientId << endl;
            return patientId;
        } else {
            cout << "No emergencies to handle" << endl;
            return -1;
        }
    }

    void bookAppointment(int doctorId, int patientId) {
        bool doctorFound = false, patientFound = false;

        for (const auto& doc : doctors) {
            if (doc.getId() == doctorId) {
                doctorFound = true;
                break;
            }
        }

        for (const auto& pat : patients) {
            if (pat.getId() == patientId) {
                patientFound = true;
                break;
            }
        }

        if (!doctorFound) {
            cout << "Doctor ID " << doctorId << " not found!" << endl;
            return;
        }

        if (!patientFound) {
            cout << "Patient ID " << patientId << " not found!" << endl;
            return;
        }

        for (auto& doctor : doctors) {
            if (doctor.getId() == doctorId) {
                doctor.addAppointment(patientId);
                return;
            }
        }
    }

    void displayPatientInfo(int patientId) {
        for (const auto& patient : patients) {
            if (patient.getId() == patientId) {
                cout << "\nPatient Information:" << endl;
                cout << "ID: " << patient.getId() << endl;
                cout << "Name: " << patient.getName() << endl;
                cout << "Admission Status: " << (patient.getAdmissionStatus() ? "Admitted" : "Not admitted") << endl;
                if (patient.getAdmissionStatus()) {
                    cout << "Room Type: " << patient.getRoomTypeString() << endl;
                }
                return;
            }
        }
        cout << "Patient ID " << patientId << " not found!" << endl;
    }

    void displayDoctorInfo(int doctorId) {
        for (const auto& doctor : doctors) {
            if (doctor.getId() == doctorId) {
                cout << "\nDoctor Information:" << endl;
                cout << "ID: " << doctor.getId() << endl;
                cout << "Name: " << doctor.getName() << endl;
                cout << "Department: " << doctor.getDepartment() << endl;
                return;
            }
        }
        cout << "Doctor ID " << doctorId << " not found!" << endl;
    }


    Patient* getPatient(int patientId) {
        for (auto& patient : patients) {
            if (patient.getId() == patientId) {
                return &patient;
            }
        }
        return nullptr;
    }

    Doctor* getDoctor(int doctorId) {
        for (auto& doctor : doctors) {
            if (doctor.getId() == doctorId) {
                return &doctor;
            }
        }
        return nullptr;
    }
};


int main() {
    Hospital hospital;

    cout << "=== Hospital Management System ===" << endl;


    cout << "\n--- Registering Patients ---" << endl;
    int p1 = hospital.registerPatient("John Doe", 35, "555-1234");
    int p2 = hospital.registerPatient("Jane Smith", 28, "555-5678");
    int p3 = hospital.registerPatient("Mike Johnson", 45, "555-9012");


    cout << "\n--- Adding Doctors ---" << endl;
    int d1 = hospital.addDoctor("Dr. Smith", CARDIOLOGY);
    int d2 = hospital.addDoctor("Dr. Brown", NEUROLOGY);
    int d3 = hospital.addDoctor("Dr. Lee", PEDIATRICS);


    cout << "\n--- Admitting Patients ---" << endl;
    hospital.admitPatient(p1, PRIVATE_ROOM);
    hospital.admitPatient(p2, ICU);
    hospital.admitPatient(p1, SEMI_PRIVATE);


    cout << "\n--- Booking Appointments ---" << endl;
    hospital.bookAppointment(d1, p1);
    hospital.bookAppointment(d1, p2);
    hospital.bookAppointment(d2, p3);
    hospital.bookAppointment(999, p1);
    hospital.bookAppointment(d1, 999);


    cout << "\n--- Medical Tests ---" << endl;
    Patient* patient = hospital.getPatient(p1);
    if (patient) {
        patient->requestTest("Blood Test");
        patient->requestTest("X-Ray");
        patient->performTest();
        patient->performTest();
        patient->performTest();
    }


    cout << "\n--- Emergency Cases ---" << endl;
    hospital.addEmergency(p3);
    hospital.addEmergency(p1);
    hospital.handleEmergency();
    hospital.handleEmergency();
    hospital.handleEmergency();


    cout << "\n--- Doctor Seeing Patients ---" << endl;
    Doctor* doctor = hospital.getDoctor(d1);
    if (doctor) {
        doctor->seePatient();
        doctor->seePatient();
        doctor->seePatient();
    }


    cout << "\n--- Displaying Information ---" << endl;
    hospital.displayPatientInfo(p1);
    hospital.displayPatientInfo(p2);
    hospital.displayPatientInfo(999);

    hospital.displayDoctorInfo(d1);
    hospital.displayDoctorInfo(d2);
    hospital.displayDoctorInfo(999);


    cout << "\n--- Medical Records ---" << endl;
    if (patient) {
        patient->addMedicalRecord("Annual checkup completed");
        patient->addMedicalRecord("Prescribed medication for hypertension");
        patient->displayHistory();
    }


    cout << "\n--- Edge Cases ---" << endl;
    Hospital emptyHospital;
    emptyHospital.displayPatientInfo(1);
    emptyHospital.displayDoctorInfo(1);
    emptyHospital.handleEmergency();


    cout << "\n--- Discharging Patients ---" << endl;
    if (patient) {
        patient->dischargePatient();
        patient->dischargePatient();
    }

    return 0;
}
