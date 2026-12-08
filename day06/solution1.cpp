#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <iterator>
#include <algorithm>
using namespace std;


//find the centre node given the connections in the input
int main()
{
    map<int, set<int>> nodes;
    ifstream inputFile("input.txt");

    string line;
    int node;
    while (getline(inputFile, line)) {
        node = stoi(line.substr(0,line.find("-")));
        string temp = "";
        line += ",";
        for(int i = line.find("-") + 1; i < line.length(); i++){
            if(line[i] == ','){
                if(nodes.count(node) == 0){
                    set<int> tn;
                    tn.insert(stoi(temp));
                    nodes.insert({node, tn});
                }
                else{
                    nodes[node].insert(stoi(temp));
                }

                if(nodes.count(stoi(temp) == 0)){
                    set<int> tn;
                    tn.insert(node);
                    nodes.insert({stoi(temp), tn});
                }
                else{
                    nodes[stoi(temp)].insert(node);
                }
                temp = "";
            }
            else{
                temp += line[i];
            }
        }
    }
    inputFile.close();
 
    set<int> discovered;
    for(auto n : nodes){
        if(n.second.size() <4){
            discovered.insert(n.first);
        }
    }
    for(int d: discovered){
        nodes.erase(d);
    }
    while(true){
        set<int> new_discovered;
        for(auto n : nodes){
            
           if (std::vector<int> common; std::set_intersection(n.second.begin(), n.second.end(), discovered.begin(), discovered.end(),std::back_inserter(common)), !common.empty()) {
                new_discovered.insert(n.first);
            }
        }

        if(new_discovered.size() == 1){
            cout << *new_discovered.begin() << "\n";
            break;
        }
        for(int d: new_discovered){
            discovered.insert(d);
            nodes.erase(d);
        }
    }

}