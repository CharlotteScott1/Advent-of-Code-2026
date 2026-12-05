#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;
#include <numeric> 

// Calculate the sum of all possible numbers for at most 3 button presses as defined in input.
int calc(vector<string> c){
    string output = "0";
    for(string i: c){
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


    }
    return stoi(output);
}
int main()
{
    vector<string> instructions {"[x]"};
    
    ifstream inputFile("input.txt");

    string line;
    while (getline(inputFile, line, ' ')) {
       instructions.push_back(line);
    }
    inputFile.close();


    vector<vector<string>> combinations;
    for(string i : instructions){
         for(string j: instructions){
            for(string k : instructions){
                combinations.push_back({i,j,k});
                //cout << combinations.at(combinations.size()-1)[0] <<", " << combinations.at(combinations.size()-1)[1]<< ", "  << combinations.at(combinations.size()-1)[2]<< "\n";
            }
        }
    }

    set<int> totals;
    for(vector<string> c : combinations){
        totals.insert(calc(c));
    }
    
    int total =std::accumulate(totals.begin(), totals.end(), 0);;
 
    cout << total;


}