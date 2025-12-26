/*
 * Memory Allocation Algorithms Simulation
 * 
 * This program demonstrates three memory allocation algorithms:
 * 1. First Fit - Allocates the first available block that is large enough
 * 2. Best Fit - Allocates the smallest available block that is large enough
 * 3. Worst Fit - Allocates the largest available block that is large enough
 * 
 * The program calculates and displays:
 * - Internal fragmentation (waste within allocated blocks)
 * - External fragmentation (unused blocks)
 * - Success rate of allocations
 */

#include <iostream>
#include <string>

using namespace std;

// Maximum number of memory blocks and processes that can be handled
const int MAX_COUNT = 100;

/**
 * Displays the results of memory allocation algorithm
 * 
 * @param title - Name of the algorithm (First Fit, Best Fit, or Worst Fit)
 * @param numProcesses - Total number of processes to allocate
 * @param processes - Array containing sizes of each process
 * @param allocated - Array containing block index allocated to each process (-1 if not allocated)
 * @param numBlocks - Total number of memory blocks
 * @param blocks - Array containing remaining size in each block after allocation
 */
void displayResults(string title, int numProcesses, int processes[], int allocated[], int numBlocks, int blocks[]) {
    // Variables to track fragmentation and allocation statistics
    int totalInternalWaste = 0;        // Sum of remaining space in allocated blocks
    int externalFragmentation = 0;    // Sum of sizes of completely unused blocks
    int occupiedCount = 0;            // Number of successfully allocated processes
    bool isOccupied[MAX_COUNT] = {false};  // Track which blocks have been allocated to processes

    // Display header with algorithm name
    cout << "\n-------------------- " << title << " --------------------" << endl;
    cout << "Process No.\t\tSize\t\tBlock No.\tRem. in Block" << endl;

    // Display allocation details for each process
    for (int i = 0; i < numProcesses; i++) {
        cout <<"\t"<< i + 1 << "\t\t\t" << processes[i] << " KB\t\t\t";
        
        // Check if process was successfully allocated
        if (allocated[i] != -1) {
            // Process allocated: show block number and remaining space
            cout << allocated[i] + 1 << "\t\t\t" << blocks[allocated[i]] << " KB";
            isOccupied[allocated[i]] = true;  // Mark this block as occupied
            occupiedCount++;                  // Increment success counter
            // Internal waste = remaining space in the allocated block
            totalInternalWaste += blocks[allocated[i]];
        } else {
            // Process not allocated: no suitable block found
            cout << "Not Allocated" << "\t--";
        }
        cout << endl;
    }

    // Calculate external fragmentation (sum of all unused blocks)
    for (int i = 0; i < numBlocks; i++) {
        if (!isOccupied[i]) {
            // Block was never allocated to any process
            externalFragmentation += blocks[i];
        }
    }

    // Display summary statistics
    cout << "Total Internal Waste: " << totalInternalWaste << " KB" << endl;
    cout << "External Fragmentation (Unused Blocks): " << externalFragmentation << " KB" << endl;
    cout << "Success: " << occupiedCount << "/" << numProcesses << endl;
}

/**
 * First Fit Memory Allocation Algorithm
 * 
 * Strategy: Allocates the first available memory block that is large enough
 * to accommodate the process. It searches from the beginning and stops at
 * the first suitable block.
 * 
 * Advantages: Fast execution, simple implementation
 * Disadvantages: May lead to more external fragmentation
 * 
 * @param numBlocks - Number of memory blocks available
 * @param blocks - Array containing sizes of memory blocks
 * @param numProcesses - Number of processes to allocate
 * @param processes - Array containing sizes of processes
 */
void firstFit(int numBlocks, int blocks[], int numProcesses, int processes[]) {
    // Create temporary copies to preserve original data
    int tempBlocks[MAX_COUNT], allocated[MAX_COUNT];
    
    // Initialize: copy original block sizes and mark all processes as unallocated
    for (int i = 0; i < numBlocks; i++) tempBlocks[i] = blocks[i];
    for (int i = 0; i < numProcesses; i++) allocated[i] = -1;  // -1 means not allocated

    // For each process, find a suitable block
    for (int i = 0; i < numProcesses; i++) {
        // Search from the first block to find the first one that fits
        for (int j = 0; j < numBlocks; j++) {
            // Check if current block has enough space for the process
            if (tempBlocks[j] >= processes[i]) {
                // Allocate process to this block
                allocated[i] = j;
                // Update remaining space in the block
                tempBlocks[j] -= processes[i];
                // Break: stop searching once we find the first fit
                break;
            }
        }
    }
    
    // Display the results of First Fit algorithm
    displayResults("First Fit", numProcesses, processes, allocated, numBlocks, tempBlocks);
}

/**
 * Best Fit Memory Allocation Algorithm
 * 
 * Strategy: Allocates the smallest available memory block that is large enough
 * to accommodate the process. It searches all blocks and chooses the one that
 * leaves the minimum remaining space.
 * 
 * Advantages: Minimizes internal fragmentation, better space utilization
 * Disadvantages: Slower than First Fit (must check all blocks), may create
 *                 many small unusable fragments
 * 
 * @param numBlocks - Number of memory blocks available
 * @param blocks - Array containing sizes of memory blocks
 * @param numProcesses - Number of processes to allocate
 * @param processes - Array containing sizes of processes
 */
void bestFit(int numBlocks, int blocks[], int numProcesses, int processes[]) {
    // Create temporary copies to preserve original data
    int tempBlocks[MAX_COUNT], allocated[MAX_COUNT];
    
    // Initialize: copy original block sizes and mark all processes as unallocated
    for (int i = 0; i < numBlocks; i++) tempBlocks[i] = blocks[i];
    for (int i = 0; i < numProcesses; i++) allocated[i] = -1;  // -1 means not allocated

    // For each process, find the best fitting block
    for (int i = 0; i < numProcesses; i++) {
        int bestIdx = -1;  // Index of the best fitting block (smallest that fits)
        
        // Search through all blocks to find the smallest one that fits
        for (int j = 0; j < numBlocks; j++) {
            // Check if current block has enough space
            if (tempBlocks[j] >= processes[i]) {
                // If no best block found yet, or current block is smaller than best
                if (bestIdx == -1 || tempBlocks[bestIdx] > tempBlocks[j]) {
                    bestIdx = j;  // Update best block index
                }
            }
        }
        
        // If a suitable block was found, allocate the process
        if (bestIdx != -1) {
            allocated[i] = bestIdx;
            // Update remaining space in the allocated block
            tempBlocks[bestIdx] -= processes[i];
        }
    }
    
    // Display the results of Best Fit algorithm
    displayResults("Best Fit", numProcesses, processes, allocated, numBlocks, tempBlocks);
}

/**
 * Worst Fit Memory Allocation Algorithm
 * 
 * Strategy: Allocates the largest available memory block that is large enough
 * to accommodate the process. It searches all blocks and chooses the one that
 * leaves the maximum remaining space.
 * 
 * Advantages: Leaves larger free blocks for future allocations, may reduce
 *             external fragmentation in some cases
 * Disadvantages: Slower than First Fit, may waste more space (higher internal
 *                fragmentation), may create many small unusable fragments
 * 
 * @param numBlocks - Number of memory blocks available
 * @param blocks - Array containing sizes of memory blocks
 * @param numProcesses - Number of processes to allocate
 * @param processes - Array containing sizes of processes
 */
void worstFit(int numBlocks, int blocks[], int numProcesses, int processes[]) {
    // Create temporary copies to preserve original data
    int tempBlocks[MAX_COUNT], allocated[MAX_COUNT];
    
    // Initialize: copy original block sizes and mark all processes as unallocated
    for (int i = 0; i < numBlocks; i++) tempBlocks[i] = blocks[i];
    for (int i = 0; i < numProcesses; i++) allocated[i] = -1;  // -1 means not allocated

    // For each process, find the worst fitting block (largest that fits)
    for (int i = 0; i < numProcesses; i++) {
        int worstIdx = -1;  // Index of the worst fitting block (largest that fits)
        
        // Search through all blocks to find the largest one that fits
        for (int j = 0; j < numBlocks; j++) {
            // Check if current block has enough space
            if (tempBlocks[j] >= processes[i]) {
                // If no worst block found yet, or current block is larger than worst
                if (worstIdx == -1 || tempBlocks[worstIdx] < tempBlocks[j]) {
                    worstIdx = j;  // Update worst block index
                }
            }
        }
        
        // If a suitable block was found, allocate the process
        if (worstIdx != -1) {
            allocated[i] = worstIdx;
            // Update remaining space in the allocated block
            tempBlocks[worstIdx] -= processes[i];
        }
    }
    
    // Display the results of Worst Fit algorithm
    displayResults("Worst Fit", numProcesses, processes, allocated, numBlocks, tempBlocks);
}

/**
 * Main function - Entry point of the program
 * 
 * Provides a menu-driven interface to:
 * 1. Use predefined test data
 * 2. Enter custom memory blocks and processes
 * 3. Compare all three allocation algorithms
 */
int main() {
    // Variables to store user input and data
    int numBlocks;      // Number of memory blocks
    int numProcesses;   // Number of processes to allocate
    int choice;         // User's menu choice
    int blocks[MAX_COUNT];      // Array to store memory block sizes
    int processes[MAX_COUNT];   // Array to store process sizes

    // Display welcome message
    cout << "----------- Welcome to Memory Allocation Simulation -----------" << endl;

    // Main menu loop - continues until user chooses to quit
    while (true) {
        // Display menu options
        cout << "\n1. Predefined Data\n2. Custom Data\n3. Quit\nChoice: ";
        cin >> choice;

        // Option 1: Use predefined test data for demonstration
        if (choice == 1) {
            numBlocks = 5;
            numProcesses = 4;
            // Predefined memory blocks (in KB)
            int bSample[] = {100, 500, 200, 300, 600};
            // Predefined process sizes (in KB)
            int pSample[] = {212, 417, 112, 426};
            
            // Copy predefined data to main arrays
            for (int i = 0; i < numBlocks; i++) blocks[i] = bSample[i];
            for (int i = 0; i < numProcesses; i++) processes[i] = pSample[i];
        } 
        // Option 2: Allow user to enter custom data
        else if (choice == 2) {
            // Get number of memory blocks from user
            cout << "Enter number of blocks: "; 
            cin >> numBlocks;
            
            // Get size of each memory block
            for (int i = 0; i < numBlocks; i++) {
                cout << "Block " << i + 1 << " size: "; 
                cin >> blocks[i];
            }
            
            // Get number of processes from user
            cout << "Enter number of processes: "; 
            cin >> numProcesses;
            
            // Get size of each process
            for (int i = 0; i < numProcesses; i++) {
                cout << "Process " << i + 1 << " size: "; 
                cin >> processes[i];
            }
        } 
        // Option 3: Exit the program
        else if (choice == 3) break;
        // Invalid choice: continue loop to ask again
        else continue;

        // Execute all three algorithms with the same input data
        // This allows comparison of their performance
        firstFit(numBlocks, blocks, numProcesses, processes);
        bestFit(numBlocks, blocks, numProcesses, processes);
        worstFit(numBlocks, blocks, numProcesses, processes);
    }
    
    return 0;  // Program ends successfully
}