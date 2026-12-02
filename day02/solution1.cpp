#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

//Calculate the distance traveled along a repeating roygbv sequence given the next colour
map<char, int> waypoints = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
int main()
{
    ifstream inputFile("input.txt");

    char move;
    char current = 'r';
    int total = 0;
    while (inputFile >> move) {

        if ((waypoints[move] - waypoints[current]) > 0){
            total += (waypoints[move] - waypoints[current]);
        }
        else{
            total += (6 + waypoints[move] - waypoints[current]);

        }

        current = move;
    }
    inputFile.close();
    cout << total;
}