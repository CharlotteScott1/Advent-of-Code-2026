#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

// Find shortest string which can be repeated to make up the input when '?' can be anything

int main()
{
    map<string, int> ids;
    ifstream inputFile("input.txt");

    string line;
    int total = 0;
    char tracker = 'x';
    bool valid = false;
    string fullInput = "";
    while (getline(inputFile, line)) {
        fullInput += line;
    }
    inputFile.close();

    for(size_t i = 1; i <= fullInput.length(); i++){
        valid = true;
        for(int j = 0; j < i; j++){
            tracker = fullInput.at(j);
            for(size_t r = j; r < fullInput.length(); r+=i){
                if(tracker == '?'){ 
                    tracker = fullInput.at(r);
                }
                else if (fullInput.at(r) != '?' && fullInput.at(r) != tracker ){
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

    cout << total;

}