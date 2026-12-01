#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

// Find and multiply the three most common ids
int main()
{
    map<string, int> ids;
    ifstream inputFile("input.txt");

    string line;
    while (getline(inputFile, line)) {
        if (!line.empty()) { 
            
            if (ids.count(line) != 0){
                ids[line] += 1;
                
            }
            else{
                ids.insert({line, 1});
            }
        }   
    }
    inputFile.close();
 

    int total = 1;
    string id = "";
    for(int i = 0; i <3; i++){
        int count = 0;
    
        for(auto e : ids){
            if (e.second > count){
                count = e.second;
                id = e.first;
            }
        }
        ids[id] = 0;
        
        total *= stoi(id);
        cout << total << "\n";
    }
   
    cout << total;

}