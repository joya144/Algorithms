
#include <iostream>
#include <vector>
#include "ArcadiaEngine.h"
#include "ArcadiaEngine.cpp"

using namespace std;

int main() {

    WorldNavigator navigator;

        int n = 3;
        vector<vector<int>> roads = {
                {0, 1, 2},   
                {0, 2, 8}    
        };

        string result = navigator.sumMinDistancesBinary(n, roads);

        cout << "n = " << n << endl;
        cout << "roads = { {0,1,2}, {0,2,8} }" << endl;
        cout << "Sum of minimum distances (binary) = " << result << endl;

    return 0;
}