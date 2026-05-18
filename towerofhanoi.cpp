#include <bits/stdc++.h>
#include <thread>
#include <chrono>
#include <cstdlib>

using namespace std;

// Global state representing the 3 pegs (0 = A, 1 = B, 2 = C)
vector<int> pegs[3];
const int NUM_DISKS = 4;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void draw() {
    clearScreen();
    cout << "\n--- Tower of Hanoi ---\n\n";
    
    // Draw from the top level down to the base
    for (int level = NUM_DISKS - 1; level >= 0; --level) {
        for (int p = 0; p < 3; ++p) {
            if (level < pegs[p].size()) {
                int width = pegs[p][level] * 2;
                int padding = (NUM_DISKS * 4 - width) / 2;
                cout << string(padding, ' ') << string(width, '=') << string(padding, ' ');
            } else {
                int padding = (NUM_DISKS * 4 - 1) / 2;
                cout << string(padding, ' ') << "|" << string(padding, ' ');
            }
        }
        cout << "\n";
    }
    
    cout << string(NUM_DISKS * 12, '-') << "\n";
    int pad = (NUM_DISKS * 4 - 1) / 2;
    cout << string(pad, ' ') << "A" << string(pad, ' ')
         << string(pad, ' ') << "B" << string(pad, ' ')
         << string(pad, ' ') << "C" << string(pad, ' ') << "\n\n";

    // Pause for animation effect
    this_thread::sleep_for(chrono::milliseconds(600)); 
}

//RECURSION

void moveTower(int n, int source, int target, int temp) {
     
    // BASE CASE: If n == 0, the function returns.
    if (n > 0) {
         
        // Move the top n-1 disks from the 'source' peg to the 'temp' peg.
        moveTower(n - 1, source, temp, target);
        
        // Move the largest remaining disk to the 'target' peg.
        int disk = pegs[source].back();
        pegs[source].pop_back();
        pegs[target].push_back(disk);
        draw(); // Render the new state to the console
        
        // Move the n-1 disks from the 'temp' peg to the 'target' peg.
        moveTower(n - 1, temp, target, source);
    }
}


int main() {
    // Initialize Peg 0 (Peg A) with disks, largest at the bottom
    for (int i = NUM_DISKS; i > 0; --i) {
        pegs[0].push_back(i);
    }
    
    draw();
    
    // Start the recursion
    moveTower(NUM_DISKS, 0, 2, 1);
    
    cout << "Solved in O(2^n) time complexity!\n";
    
    return 0;
}