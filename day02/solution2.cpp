#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

//Maximize the total distance traveled by reordering the instructions so each step always picks the remaining color furthest ahead in the roygbv cycle.
vector<char> waypointsOrder = {'r','o','y','g','b','v'};
map<char, int> waypoints = {{'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0}};
int main()
{
    ifstream inputFile("input.txt");

    char move;
    while (inputFile >> move) {
        waypoints[move] += 1;
    }
    inputFile.close();

    int total = 0;
    int current = 0;

    int tried = 0;    
    total = waypoints['r'] * 6;
    waypoints['r'] = 0;

    while(tried < 6){
        for(int i = 5; i > 0; i--){
            tried++;
            if (waypoints[waypointsOrder[(i + current)%6]] > 0){
                total += ((waypoints[waypointsOrder[(i + current)%6]] -1) * 6 + i);
                waypoints[waypointsOrder[(i + current)%6]] = 0;
                current = (i + current)%6;
                break;
            }
        }
    }

    cout << total;
}