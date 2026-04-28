/**
 * main_test_student.cpp
 * Basic "Happy Path" Test Suite for ArcadiaEngine
 * Use this to verify your basic logic against the assignment examples.
 */

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <functional>
#include "ArcadiaEngine.h" 
#include "ArcadiaEngine.cpp"

using namespace std;

// ==========================================
// FACTORY FUNCTIONS (LINKING)
// ==========================================
// These link to the functions at the bottom of your .cpp file
extern "C" {
    PlayerTable* createPlayerTable();
    Leaderboard* createLeaderboard();
    AuctionTree* createAuctionTree();
}

// ==========================================
// TEST UTILITIES
// ==========================================
class StudentTestRunner {
	int count = 0;
    int passed = 0;
    int failed = 0;

public:
    void runTest(string testName, bool condition) {
		count++;
        cout << "TEST: " << left << setw(50) << testName;
        if (condition) {
            cout << "[ PASS ]";
            passed++;
        } else {
            cout << "[ FAIL ]";
            failed++;
        }
        cout << endl;
    }

    void printSummary() {
        cout << "\n==========================================" << endl;
        cout << "SUMMARY: Passed: " << passed << " | Failed: " << failed << endl;
        cout << "==========================================" << endl;
		cout << "TOTAL TESTS: " << count << endl;
        if (failed == 0) {
            cout << "Great job! All basic scenarios passed." << endl;
            cout << "Now make sure to handle edge cases (empty inputs, collisions, etc.)!" << endl;
        } else {
            cout << "Some basic tests failed. Check your logic against the PDF examples." << endl;
        }
    }
};

StudentTestRunner runner;

// ==========================================
// PART A: DATA STRUCTURES
// ==========================================

void test_PartA_DataStructures() {
    cout << "\n--- Part A: Data Structures ---" << endl;

    // 1. PlayerTable (Double Hashing)
    // Requirement: Basic Insert and Search
    PlayerTable* table = createPlayerTable();
    runner.runTest("PlayerTable: Insert 'Alice' and Search", [&]() {
        table->insert(101, "Alice");
        return table->search(101) == "Alice";
    }());
    delete table;


    // -------------------------
    runner.runTest("PlayerTable: Full Table Collision Stress", [&]() {
        PlayerTable* table = createPlayerTable();

        for (int i = 0; i < 101; i++) {
            table->insert(i * 101, "X");
        }

        // المفروض يطبع "Table is Full" من غير crash
        table->insert(99999, "OVERFLOW");

        bool ok = true;
        for (int i = 0; i < 101; i++) {
            if (table->search(i * 101) != "X") {
                ok = false;
                break;
            }
        }

        delete table;
        return ok;
    }());


    // -------------------------

// ---------------------------------------------

    // 2. Leaderboard (Skip List)
    Leaderboard* board = createLeaderboard();

    // Test A: Basic High Score
    runner.runTest("Leaderboard: Add Scores & Get Top 1", [&]() {
        board->addScore(1, 100);
        board->addScore(2, 200); // 2 is Leader
        vector<int> top = board->getTopN(1);
        return (!top.empty() && top[0] == 2);
    }());

    // Test B: Tie-Breaking Visual Example (Crucial!)
    // PDF Visual Example: Player A (ID 10) 500pts, Player B (ID 20) 500pts.
    // Correct Order: ID 10 then ID 20.
    runner.runTest("Leaderboard: Tie-Break (ID 10 before ID 20)", [&]() {
        board->addScore(10, 500);
        board->addScore(20, 500);
        vector<int> top = board->getTopN(2);
        // We expect {10, 20} NOT {20, 10}
        if (top.size() < 2) return false;
        return (top[0] == 10 && top[1] == 20); 
    }());
    
    delete board;

    // Test C: Multiple Insertions & Complex Tie-Breaks
    runner.runTest("Leaderboard: Multiple Scores & Tie-Breaks", [&]() {
        Leaderboard* board = createLeaderboard();

        // إضافة لاعبين مع درجات مختلفة وبعض tie-breaks
        board->addScore(1, 500);
        board->addScore(2, 700);
        board->addScore(3, 700); // tie-break مع player 2
        board->addScore(4, 600);
        board->addScore(5, 500); // tie-break مع player 1
        board->addScore(6, 800); // أعلى score
        board->addScore(7, 400);
        board->addScore(8, 700); // tie-break مع players 2 و 3

        // نجيب أعلى 8 لاعبين (كلهم موجودين)
        vector<int> top8 = board->getTopN(8);
        vector<int> expected = {6, 2, 3, 8, 4, 1, 5, 7};

        if (top8.size() != expected.size()) return false;
        for (size_t i = 0; i < expected.size(); i++) {
            if (top8[i] != expected[i]) return false;
        }

        // إزالة أعلى لاعب ومراجعة النتيجة
        board->removePlayer(6);
        vector<int> top5_afterRemoval = board->getTopN(5);
        vector<int> expectedAfterRemoval = {2, 3, 8, 4, 1};
        if (top5_afterRemoval.size() != expectedAfterRemoval.size()) return false;
        for (size_t i = 0; i < expectedAfterRemoval.size(); i++) {
            if (top5_afterRemoval[i] != expectedAfterRemoval[i]) return false;
        }

        delete board;
        return true;
    }());

    // Test D-mini: Stress Test with 40 Players & Multiple Removes
    runner.runTest("Leaderboard: Stress Test 40 Players", [&]() {
        Leaderboard* board = createLeaderboard();
    
        // إدخال 40 لاعب
        for (int i = 1; i <= 40; i++) {
            int score = (i % 10) + 1; // scores من 1 لـ10 (ties كتير)
            board->addScore(i, score);
        }
    
        // أعلى scores = 10 → IDs: 9, 19, 29, 39
        vector<int> expectedTop10 = {
            9, 19, 29, 39,   // score = 10
            8, 18, 28, 38,   // score = 9
            7, 17            // score = 8
        };
    
        vector<int> top10 = board->getTopN(10);
    
        if (top10.size() != expectedTop10.size()) return false;
        for (size_t i = 0; i < expectedTop10.size(); i++) {
            if (top10[i] != expectedTop10[i]) return false;
        }
    
        // removes متتالية
        board->removePlayer(9);
        board->removePlayer(19);
        board->removePlayer(29);
        board->removePlayer(39);
        board->removePlayer(8);
    
        // المتوقع بعد الحذف (Top 10)
        vector<int> expectedAfterRemoval = {
            18, 28, 38,      // score = 9
            7, 17, 27, 37,   // score = 8
            6, 16, 26        // score = 7
        };
    
        vector<int> top10_afterRemoval = board->getTopN(10);
    
        if (top10_afterRemoval.size() != expectedAfterRemoval.size()) return false;
        for (size_t i = 0; i < expectedAfterRemoval.size(); i++) {
            if (top10_afterRemoval[i] != expectedAfterRemoval[i]) return false;
        }
    
        delete board;
        return true;
    }());


    // Test E: Same Score Stress + Removals
    runner.runTest("Leaderboard: Same Score Ordering & Remove", [&]() {
        Leaderboard* board = createLeaderboard();

        // كلهم نفس الـ score
        board->addScore(10, 50);
        board->addScore(5, 50);
        board->addScore(20, 50);
        board->addScore(1, 50);
        board->addScore(15, 50);

        // الترتيب المفروض يكون بالـ ID تصاعدي
        vector<int> expected = {1, 5, 10, 15, 20};
        vector<int> top = board->getTopN(5);

        if (top != expected) return false;

        // حذف من النص
        board->removePlayer(10);

        vector<int> expectedAfter = {1, 5, 15, 20};
        vector<int> after = board->getTopN(4);

        if (after != expectedAfter) return false;

        // حذف أول وآخر
        board->removePlayer(1);
        board->removePlayer(20);

        vector<int> finalExpected = {5, 15};
        vector<int> finalTop = board->getTopN(2);

        delete board;
        return finalTop == finalExpected;
    }());


    

// -----------------------------------------------
    // 3. AuctionTree (Red-Black Tree)
    // Requirement: Insert items without crashing
    // AuctionTree* tree = createAuctionTree();
    // runner.runTest("AuctionTree: Insert Items", [&]() {
    //     tree->insertItem(1, 100);
    //     tree->insertItem(2, 50);
    //     return true; // Pass if no crash
    // }());
    // delete tree;


    // 2

    // AuctionTree* tree = createAuctionTree();
    // runner.runTest("AuctionTree: Insert Multiple Items (Rotation Case)", [&]() {
    //     tree->insertItem(30, 300);
    //     tree->insertItem(20, 200);
    //     tree->insertItem(10, 100); // Left-Left case → rotation
    //     tree->insertItem(25, 250);
    //     tree->insertItem(40, 400);
    //     return true; // Pass if no crash
    // }());
    // delete tree;


    // 3

    // AuctionTree* tree = createAuctionTree();
    // runner.runTest("AuctionTree: Delete Leaf and Internal Node", [&]() {
    //     tree->insertItem(10, 100);
    //     tree->insertItem(20, 200);
    //     tree->insertItem(30, 300);
    //     tree->insertItem(25, 250);

    //     tree->deleteItem(25); // delete leaf
    //     tree->deleteItem(20); // delete internal node

    //     return true; // Pass if no crash
    // }());
    // delete tree;


    // 4

    AuctionTree* tree = createAuctionTree();
    runner.runTest("AuctionTree: Repeated Root Deletion", [&]() {
        tree->insertItem(50, 500);
        tree->insertItem(30, 300);
        tree->insertItem(70, 700);
        tree->insertItem(20, 200);
        tree->insertItem(40, 400);
        tree->insertItem(60, 600);
        tree->insertItem(80, 800);
    
        tree->deleteItem(50); // delete root
        tree->deleteItem(60);
        tree->deleteItem(30);
        tree->deleteItem(70);
    
        return true; // Pass if no crash
    }());
    delete tree;


}

// ==========================================
// PART B: INVENTORY SYSTEM
// ==========================================

void test_PartB_Inventory() {
    cout << "\n--- Part B: Inventory System ---" << endl;

    // 1. Loot Splitting (Partition)
    // PDF Example: coins = {1, 2, 4} -> Best split {4} vs {1,2} -> Diff 1
    runner.runTest("LootSplit: {1, 2, 4} -> Diff 1", [&]() {
        vector<int> coins = {1, 2, 4};
        return InventorySystem::optimizeLootSplit(3, coins) == 1;
    }());

    // 2. Inventory Packer (Knapsack)
    // PDF Example: Cap=10, Items={{1,10}, {2,20}, {3,30}}. All fit. Value=60.
    runner.runTest("Knapsack: Cap 10, All Fit -> Value 60", [&]() {
        vector<pair<int, int>> items = {{1, 10}, {2, 20}, {3, 30}};
        return InventorySystem::maximizeCarryValue(10, items) == 60;
    }());

    // 3. Chat Autocorrect (String DP)
    // PDF Example: "uu" -> "uu" or "w" -> 2 possibilities
    runner.runTest("ChatDecorder: 'uu' -> 2 Possibilities", [&]() {
        return InventorySystem::countStringPossibilities("uu") == 2;
    }());

    runner.runTest("LootSplit: Large Set", [&]() {
    vector<int> coins = {3, 1, 4, 2, 2, 7, 5, 6};
    return InventorySystem::optimizeLootSplit(coins.size(), coins) == 0; // فرق = 0
    }());


    runner.runTest("LootSplit: All Same Coins", [&]() {
        vector<int> coins = {5, 5, 5, 5, 5, 5};
        return InventorySystem::optimizeLootSplit(coins.size(), coins) == 0;
    }());

    runner.runTest("LootSplit: Impossible Equal Split", [&]() {
        vector<int> coins = {1, 2, 5};
        return InventorySystem::optimizeLootSplit(coins.size(), coins) == 2;
    }());

}



// ==========================================
// PART C: WORLD NAVIGATOR
// ==========================================

void test_PartC_Navigator() {
    cout << "\n--- Part C: World Navigator ---" << endl;

    // 1. Safe Passage (Path Exists)
    // PDF Example: 0-1, 1-2. Path 0->2 exists.
    runner.runTest("PathExists: 0->1->2 -> True", [&]() {
        vector<vector<int>> edges = {{0, 1}, {1, 2}};
        return WorldNavigator::pathExists(3, edges, 0, 2) == true;
    }());

    // ------------------------------------------------

    // Part C: Safe Passage - Hard Test
    runner.runTest("PathExists: Complex Graph, path exists", [&]() {
        int n = 7; // 7 nodes
        vector<vector<int>> edges = {
            {0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {4, 5}, {5, 6}
        };
        // Path from 0 to 6 exists: 0->1->3->4->5->6
        return WorldNavigator::pathExists(n, edges, 0, 6) == true;
    }());

    runner.runTest("PathExists: Complex Graph, no path", [&]() {
        int n = 7;
        vector<vector<int>> edges = {
            {0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}, {5, 6} // disconnected component
        };
        // Path from 0 to 6 does NOT exist
        return WorldNavigator::pathExists(n, edges, 0, 6) == false;
    }());

    // ---------------------------------------

    // 2. The Bribe (MST)
    // PDF Example: 3 Nodes. Roads: {0,1,10}, {1,2,5}, {0,2,20}. Rate=1.
    // MST should pick 10 and 5. Total 15.
    runner.runTest("MinBribeCost: Triangle Graph -> Cost 15", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 10, 0}, 
            {1, 2, 5, 0}, 
            {0, 2, 20, 0}
        };
        // n=3, m=3, goldRate=1, silverRate=1
        return WorldNavigator::minBribeCost(3, 3, 1, 1, roads) == 15;
    }());


    // -------------------------------------------
    // Part C: MinBribeCost - Hard Test
    runner.runTest("MinBribeCost: Complex Graph with Mixed Rates", [&]() {
        int n = 6, m = 9;
        int goldRate = 2, silverRate = 3;
        vector<vector<int>> roads = {
            {0, 1, 4, 0},   // silver
            {0, 2, 2, 1},   // gold
            {1, 2, 1, 0},   // silver
            {1, 3, 7, 1},   // gold
            {2, 3, 3, 0},   // silver
            {2, 4, 5, 1},   // gold
            {3, 4, 6, 0},   // silver
            {3, 5, 2, 1},   // gold
            {4, 5, 4, 0}    // silver
        };
        // حساب يدوي:
        // MST edges: choose edges with minimal total cost considering rates
        // 0-2 (gold) = 2*2 = 4
        // 1-2 (silver) = 1*3 = 3
        // 2-3 (silver) = 3*3 = 9
        // 3-5 (gold) = 2*2 = 4
        // 2-4 (gold) = 5*2 = 10
        // Total = 4+3+9+4+10 = 30
        return WorldNavigator::minBribeCost(n, m, goldRate, silverRate, roads) == 30;
    }());


    // -------------------------------------------

    // 3. Teleporter (Binary Sum APSP)
    // PDF Example: 0-1 (1), 1-2 (2). Distances: 1, 2, 3. Sum=6 -> "110"
    runner.runTest("BinarySum: Line Graph -> '110'", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 1},
            {1, 2, 2}
        };
        return WorldNavigator::sumMinDistancesBinary(3, roads) == "110";
    }());


    runner.runTest("BinarySum: Single Edge -> '100'", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 4}
        };
        return WorldNavigator::sumMinDistancesBinary(2, roads) == "100";
    }());



    runner.runTest("BinarySum: Disconnected -> '1010'", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 2},
            {0, 2, 8}
        };
        return WorldNavigator::sumMinDistancesBinary(3, roads) == "1010";
    }());



    // Triangle Graph
    // Distances: 1, 3, 2 → Sum = 6 → "110"
    runner.runTest("BinarySum: Triangle Graph -> '110'", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 1},
            {1, 2, 3},
            {0, 2, 2}
        };
        return WorldNavigator::sumMinDistancesBinary(3, roads) == "110";
    }());

    // Square with shortcut
    // Shortest distances:
    // 0-1=1, 0-2=2, 0-3=3
    // 1-2=1, 1-3=2
    // 2-3=1
    // Sum = 10 → "1010"
    runner.runTest("BinarySum: Square Graph -> '1010'", [&]() {
        vector<vector<int>> roads = {
            {0, 1, 1},
            {1, 2, 1},
            {2, 3, 1},
            {0, 3, 10}
        };
        return WorldNavigator::sumMinDistancesBinary(4, roads) == "1010";
    }());






}

// ==========================================
// PART D: SERVER KERNEL
// ==========================================

// void test_PartD_Kernel() {
//     cout << "\n--- Part D: Server Kernel ---" << endl;

//     // 1. Task Scheduler
//     // PDF Example: Tasks={A, A, B}, n=2.
//     // Order: A -> B -> idle -> A. Total intervals: 4.
//     runner.runTest("Scheduler: {A, A, B}, n=2 -> 4 Intervals", [&]() {
//         vector<char> tasks = {'A', 'A', 'B'};
//         return ServerKernel::minIntervals(tasks, 2) == 4;
//     }());
// }



void test_PartD_Kernel() {
    cout << "\n--- Part D: Server Kernel ---" << endl;

    // 1. Task Scheduler
    // PDF Example: Tasks={A, A, B}, n=2.
    // Order: A -> B -> idle -> A. Total intervals: 4.
    runner.runTest("Scheduler: {A, A, B}, n=2 -> 4 Intervals", [&]() {
        vector<char> tasks = {'A', 'A', 'B'};
        return ServerKernel::minIntervals(tasks, 2) == 4;
    }());

    runner.runTest("Scheduler: {A}, n=0 -> 1 Interval", [&]() {
    vector<char> tasks = {'A'};
    return ServerKernel::minIntervals(tasks, 0) == 1;
    }());

    runner.runTest("Scheduler: {A, A, B}, n=0 -> 3 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'B'};
    return ServerKernel::minIntervals(tasks, 0) == 3;
    }());

    runner.runTest("Scheduler: {A, B, C, D}, n=3 -> 4 Intervals", [&]() {
    vector<char> tasks = {'A', 'B', 'C', 'D'};
    return ServerKernel::minIntervals(tasks, 3) == 4;
    }());

    runner.runTest("Scheduler: {A, A, A}, n=2 -> 7 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'A'};
    return ServerKernel::minIntervals(tasks, 2) == 7;
    }());

    runner.runTest("Scheduler: {A, A, B, B}, n=1 -> 4 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'B', 'B'};
    return ServerKernel::minIntervals(tasks, 1) == 4;
    }());

    runner.runTest("Scheduler: {A, A, A, B}, n=2 -> 7 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'A', 'B'};
    return ServerKernel::minIntervals(tasks, 2) == 7;
    }());

    runner.runTest("Scheduler: {A, A, B, B}, n=2 -> 5 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'B', 'B'};
    return ServerKernel::minIntervals(tasks, 2) == 5;
    }());

    runner.runTest("Scheduler: {A, A, B, B, C, C}, n=2 -> 6 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'B', 'B', 'C', 'C'};
    return ServerKernel::minIntervals(tasks, 2) == 6;
    }());

    runner.runTest("Scheduler: {A, A, A, A, B, C}, n=2 -> 10 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'A', 'A', 'B', 'C'};
    return ServerKernel::minIntervals(tasks, 2) == 10;
    }());

    runner.runTest("Scheduler: {A, A, B}, n=10 -> 12 Intervals", [&]() {
    vector<char> tasks = {'A', 'A', 'B'};
    return ServerKernel::minIntervals(tasks, 10) == 12;
    }());


}

int main() {
    cout << "Arcadia Engine - Student Happy Path Tests" << endl;
    cout << "-----------------------------------------" << endl;

    test_PartA_DataStructures();
    test_PartB_Inventory();
    test_PartC_Navigator();
    test_PartD_Kernel();

    runner.printSummary();

    return 0;
}