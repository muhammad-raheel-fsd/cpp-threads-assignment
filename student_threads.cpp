#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <chrono>
#include <climits>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

#define NUM_STUDENTS 40
#define NUM_THREADS 4
#define STUDENTS_PER_THREAD 10

// ============================================
// Q1: Student Data Structure
// ============================================
struct Student {
    string name;
    int roll_no;
    int marks;
    int bonus_marks;
};

Student students[NUM_STUDENTS];

// Store time spent by each thread
double thread_times[NUM_THREADS];

// Store min/max results for Q4
struct GroupResult {
    int min_index;
    int max_index;
};

GroupResult group_results[NUM_THREADS];

// ============================================
// Q1: Input/Generate Student Data
// ============================================
void input_student_data() {
    vector<string> names = {
        "Ali Khan", "Sara Ahmed", "Hassan Malik", "Fatima Shah", "Omar Raza",
        "Ayesha Butt", "Bilal Iqbal", "Zainab Ali", "Ahmed Qureshi", "Maryam Hassan",
        "Usman Tariq", "Hira Nazir", "Fahad Aslam", "Sana Pervez", "Imran Akram",
        "Nadia Kamal", "Rizwan Javed", "Amna Saleem", "Kashif Mehmood", "Rabia Anwar",
        "Waqas Hamid", "Saima Bashir", "Adnan Farooq", "Lubna Riaz", "Tahir Mahmood",
        "Asma Khalid", "Naveed Akhtar", "Huma Shahid", "Junaid Rafiq", "Farah Nawaz",
        "Kamran Yousaf", "Sadia Noor", "Faisal Zahid", "Nida Arshad", "Shoaib Latif",
        "Mehwish Saeed", "Aamir Waseem", "Samina Ejaz", "Zubair Munir", "Bushra Tanveer"
    };

    srand(time(nullptr));

    cout << "============================================" << endl;
    cout << "   Q1: INPUT DATA FOR 40 STUDENTS" << endl;
    cout << "============================================" << endl << endl;

    for (int i = 0; i < NUM_STUDENTS; i++) {
        students[i].name = names[i];
        students[i].roll_no = i + 1;
        students[i].marks = 40 + rand() % 61;  // Random marks 40-100
        students[i].bonus_marks = 0;

        cout << "Roll " << setw(2) << students[i].roll_no << ": "
             << setw(20) << left << students[i].name
             << " Marks: " << students[i].marks << endl;
    }
    cout << endl;
}

// ============================================
// Q2: Thread Function - Assign Bonus Marks
// ============================================
void assign_bonus_marks(int thread_id, int start_index, int end_index) {
    auto start = chrono::high_resolution_clock::now();

    // Process students in this thread's range
    for (int i = start_index; i < end_index; i++) {
        int marks = students[i].marks;

        // Bonus marks table from Q2
        if (marks >= 80 && marks <= 98) {
            students[i].bonus_marks = 2;
        }
        else if (marks >= 60 && marks <= 79) {
            students[i].bonus_marks = 3;
        }
        else if (marks >= 50 && marks <= 59) {
            students[i].bonus_marks = 5;
        }
        else {
            students[i].bonus_marks = 0;
        }
    }

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    thread_times[thread_id] = duration.count();
}

// ============================================
// Q4: Thread Function - Find Min/Max in Group
// ============================================
void find_min_max(int thread_id, int start_index, int end_index) {
    auto start = chrono::high_resolution_clock::now();

    int min_marks = INT_MAX;
    int max_marks = INT_MIN;
    int min_idx = start_index;
    int max_idx = start_index;

    // Find min and max in this group
    for (int i = start_index; i < end_index; i++) {
        if (students[i].marks < min_marks) {
            min_marks = students[i].marks;
            min_idx = i;
        }
        if (students[i].marks > max_marks) {
            max_marks = students[i].marks;
            max_idx = i;
        }
    }

    group_results[thread_id].min_index = min_idx;
    group_results[thread_id].max_index = max_idx;

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;
    thread_times[thread_id] = duration.count();
}

// ============================================
// MAIN FUNCTION
// ============================================
int main() {
    vector<thread> threads;

    // Q1: Input student data
    input_student_data();

    // ============================================
    // Q2: Assign Bonus Marks Using Threads
    // ============================================
    cout << "============================================" << endl;
    cout << "   Q2: ASSIGNING BONUS MARKS WITH THREADS" << endl;
    cout << "============================================" << endl << endl;

    // Create 4 threads, each handling 10 students
    for (int i = 0; i < NUM_THREADS; i++) {
        int start_idx = i * STUDENTS_PER_THREAD;
        int end_idx = (i + 1) * STUDENTS_PER_THREAD;
        threads.push_back(thread(assign_bonus_marks, i, start_idx, end_idx));
    }

    // Wait for all threads to complete
    for (auto& t : threads) {
        t.join();
    }
    threads.clear();

    // Display results
    cout << setw(20) << left << "Name"
         << setw(8) << right << "Roll"
         << setw(8) << "Marks"
         << setw(8) << "Bonus"
         << setw(8) << "Total" << endl;
    cout << "----------------------------------------------------" << endl;

    for (int i = 0; i < NUM_STUDENTS; i++) {
        cout << setw(20) << left << students[i].name
             << setw(8) << right << students[i].roll_no
             << setw(8) << students[i].marks
             << setw(8) << students[i].bonus_marks
             << setw(8) << (students[i].marks + students[i].bonus_marks) << endl;
    }

    // ============================================
    // Q3: Thread Parallelism Type & Time
    // ============================================
    cout << endl << "============================================" << endl;
    cout << "   Q3: THREAD PARALLELISM TYPE & TIME" << endl;
    cout << "============================================" << endl << endl;

    cout << "TYPE: DATA PARALLELISM" << endl << endl;
    cout << "Reason:" << endl;
    cout << "- Same operation (bonus assignment) on different data" << endl;
    cout << "- Each thread processes different students" << endl;
    cout << "- All threads run the same function" << endl << endl;

    cout << "Time spent by each thread:" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < NUM_THREADS; i++) {
        cout << "Thread " << i << " (Students "
             << setw(2) << (i * STUDENTS_PER_THREAD + 1) << "-"
             << setw(2) << ((i + 1) * STUDENTS_PER_THREAD) << "): "
             << fixed << setprecision(6) << thread_times[i] << " ms" << endl;
    }

    // ============================================
    // Q4: Min/Max in Each Group
    // ============================================
    cout << endl << "============================================" << endl;
    cout << "   Q4: MIN/MAX MARKS IN EACH GROUP" << endl;
    cout << "============================================" << endl << endl;

    // Create threads for finding min/max
    for (int i = 0; i < NUM_THREADS; i++) {
        int start_idx = i * STUDENTS_PER_THREAD;
        int end_idx = (i + 1) * STUDENTS_PER_THREAD;
        threads.push_back(thread(find_min_max, i, start_idx, end_idx));
    }

    // Wait for completion
    for (auto& t : threads) {
        t.join();
    }

    // Display min/max for each group
    int group_ranges[4][2] = {{1,10}, {11,20}, {21,30}, {31,40}};

    for (int i = 0; i < NUM_THREADS; i++) {
        int min_i = group_results[i].min_index;
        int max_i = group_results[i].max_index;

        cout << "GROUP " << (i+1) << " (Roll " << group_ranges[i][0]
             << "-" << group_ranges[i][1] << "):" << endl;
        cout << "  LOWEST:  " << setw(20) << left << students[min_i].name
             << " Roll: " << setw(2) << students[min_i].roll_no
             << "  Marks: " << students[min_i].marks << endl;
        cout << "  HIGHEST: " << setw(20) << left << students[max_i].name
             << " Roll: " << setw(2) << students[max_i].roll_no
             << "  Marks: " << students[max_i].marks << endl << endl;
    }

    cout << "Time spent by each group thread:" << endl;
    cout << "----------------------------------------------------" << endl;
    for (int i = 0; i < NUM_THREADS; i++) {
        cout << "Thread " << i << " (Group " << group_ranges[i][0]
             << "-" << group_ranges[i][1] << "): "
             << fixed << setprecision(6) << thread_times[i] << " ms" << endl;
    }

    cout << endl << "============================================" << endl;
    cout << "   PROGRAM COMPLETED SUCCESSFULLY" << endl;
    cout << "============================================" << endl;

    return 0;
}
