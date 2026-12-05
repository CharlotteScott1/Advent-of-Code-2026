#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;
#include <numeric> 

// Calculate the sum of all possible numbers for any number of button presses as defined in input.
int calc(string i, string output){
    string prev_output = output;
    if (i.at(1) == '*'){
        output = to_string(stoi(output) * stoi(i.substr(2, i.length() -3)));
    }
    else if (i.at(1) == '/'){
        output = to_string(stoi(output) / stoi(i.substr(2, i.length() -3)));
    }
    else if(i.find("->") != string::npos){
        int res = -1;
        while((res = output.find(i.substr(1,i.find("->") -1))) != string::npos){
            output.replace(res, i.find("->") -1, i.substr(i.find("->") +2, i.length()-3 - i.find("->") ));
        }
    }
    else if(i.find("oct")!=string::npos){
        int octalNum[100];
        int i = 0;
        int n = stoi(output);
        while (n > 0)
        {
            octalNum[i++] = n % 8;
            n /= 8;
        }
        if(i > 0){
            output ="";
        }
        else{
            output = "0";
        }
        for (int j = i - 1; j >= 0; j--){
            output += to_string(octalNum[j]);
        }
    }

    else if (i.find("bksp") != string::npos){
        if (output.length() > 1){
            output = output.substr(0, output.length()-1);
        }
        else if (output.length() == 1){
            output = "0";
        }
    }
    else if(i == "[x]"){

    }
    else{
        if (output == "0"){
            output = i.substr(1, i.length()-2);
        }
        else{
            output += i.substr(1, i.length()-2);

        }
    }

    if (output.length() >4){
        output = prev_output;
    }

    return stoi(output);
}


int main()
{
    vector<string> instructions;
    
    ifstream inputFile("input.txt");

    string line;
    while (getline(inputFile, line, ' ')) {
       instructions.push_back(line);
    }
    inputFile.close();

    bool discovered = true;
    set<int> totals;
    totals.insert(0);
    set<int> new_totals;
    new_totals.insert(0);
    set<int> to_iter;
    int i = 0;
    string current;
    while (discovered == true){
        discovered = false;
        to_iter = new_totals;
        new_totals.clear();
        for(int i : to_iter){
            current = to_string(i);
            for(string c : instructions){
                int num = calc(c, current);
                if(totals.count(num) ==0){
                    discovered = true;
                    totals.insert(num);
                    new_totals.insert(num);
                }

            }
        }
    }

    
    int total =std::accumulate(totals.begin(), totals.end(), 0);;
 
    cout << total;


}