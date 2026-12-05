#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

// Count squares of hashes including roatations
int main()
{
    
    ifstream inputFile("input.txt");
    vector<vector<char>> map = {};
    string line;
    while (getline(inputFile, line)) {
        std::vector<char> row;
        for (char sq : line) {
            row.push_back(sq); 
        }
        map.push_back(row);
        
    }
    inputFile.close();

    
    int count = 0;
    for(size_t  i = 0; i <map.size(); i++){
        for(size_t  j = 0; j < map[i].size(); j++){
            if(map[i][j] == '#'){
                for(size_t  i2 = i+1; i2 < map.size(); i2++){
                    for(size_t  j2 = j; j2 < map.size(); j2++){
                    if (map[i2][j2] == '#'){
                        if(i + j-j2 < map.size() && j + i2-i < map[0].size() && i2 + j-j2 < map.size() && j2 +i2-i < map[0].size() && map[i+j-j2][j +i2 -i] == '#' && map[i2 + j-j2][j2 +i2-i] == '#'){
                            count++;
                        }
                        
                    }
                }
                }
            }
        }
    }

    cout << count;


}