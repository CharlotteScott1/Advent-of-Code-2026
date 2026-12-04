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
    int total = 0;
    char tracker = 'x';
    bool valid = false;
    while (getline(inputFile, line)) {
        for(size_t i = 1; i <= line.length(); i++){
            valid = true;
            for(int j = 0; j < i; j++){
                tracker = line.at(j);
                for(size_t r = j; r < line.length(); r+=i){
                    if(tracker == '?'){ 
                        tracker = line.at(r);
                    }
                    else if (line.at(r) != '?' && line.at(r) != tracker ){
                        valid = false;
                        break;
                    }
                }
                if(valid == false){
                    break;
                }
            }
            if (valid == true){
                total += i;
                break;
            }
        }
    }
    inputFile.close();
 

    cout << total;

}