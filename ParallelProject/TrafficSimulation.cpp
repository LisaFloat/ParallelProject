// CSI-4650
// Project: Parallel Traffic Simulation
// Created by Lisa Nguyen and Lucas Sirbu

#include <iostream>   // For printing output
#include <thread>     // For creating multiple threads
#include <vector>     // For storing car data
#include <chrono>     // For timing (performance comparison)

using namespace std;

// Function that represents one car's movement
void carTask(int id, int travelTime) {
    cout << "Car " << id << " is moving..." << endl;

    // Simulate the car driving by pausing this thread
    this_thread::sleep_for(chrono::seconds(travelTime));

    cout << "Car " << id << " reached its destination." << endl;
}

int main() {
    // Travel time for each car (in seconds)
    vector<int> carTimes = { 2, 3, 4 };

    // ---------- Sequential Simulation ----------
    cout << "\n--- Sequential Run ---" << endl;
    auto startSeq = chrono::high_resolution_clock::now();

    // Cars move one by one
    for (int i = 0; i < carTimes.size(); ++i) {
        carTask(i + 1, carTimes[i]);
    }

    auto endSeq = chrono::high_resolution_clock::now();
    chrono::duration<double> seqTime = endSeq - startSeq;
    cout << "Total time (Sequential): " << seqTime.count() << " seconds\n" << endl;

    // ---------- Parallel Simulation ----------
    cout << "--- Parallel Run ---" << endl;
    vector<thread> threads;  // holds all threads
    auto startPar = chrono::high_resolution_clock::now();

    // Launch each car as its own thread
    for (int i = 0; i < carTimes.size(); ++i) {
        threads.emplace_back(carTask, i + 1, carTimes[i]);
    }

    // Wait for all cars to finish
    for (auto& t : threads) {
        t.join();
    }

    auto endPar = chrono::high_resolution_clock::now();
    chrono::duration<double> parTime = endPar - startPar;
    cout << "Total time (Parallel): " << parTime.count() << " seconds" << endl;

    cout << "\nSimulation complete!" << endl;
    return 0;
}
