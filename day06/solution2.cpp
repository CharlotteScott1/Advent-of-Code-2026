#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <iterator>
#include <algorithm>
#include <iterator> 
#include <array> 
using namespace std;


//find the coordinates of 2026 after rotating based on 3 reference points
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
    vector<vector<int>> grid;
    set<int> discovered;
    int next;
    //find first corner
    for(auto n : nodes){
        if(n.second.size() <3){
            auto it = n.second.begin();

            auto it1 = n.second.begin();
            auto it2 = std::next(it1); 
            discovered.insert(n.first);
            grid.push_back({n.first, *it1});
            grid.push_back({*it2}); 

            discovered.insert(*it1);
            next = *n.second.begin();
            break;
        }
    }

    size_t  edgeNeighbours =2;
    size_t  midNeighbours = 3;
    size_t  intersectNeighbours = 1;
    int i= 0;
    bool loop = true;
    while(loop){
        for(int nn : nodes[next]){

            if(nodes[nn].size() <= midNeighbours && discovered.count(nn) == 0 ){
                if(vector<int> common; set_intersection(nodes[nn].begin(), nodes[nn].end(), discovered.begin(), discovered.end(),std::back_inserter(common)), common.size() == intersectNeighbours){

                    grid[i].push_back(nn);
                    discovered.insert(nn);
                    next = nn;

                    if(nodes[nn].size() == edgeNeighbours){
                        if (edgeNeighbours == 2){edgeNeighbours++; midNeighbours++;intersectNeighbours++;}
                        i++;
                        next = grid[i][0];
                        discovered.insert(next);
                        if (next == -1){
                            loop = false;
                            grid.pop_back();
                            break;
                        }
                        if(nodes[next].size() == edgeNeighbours){
                            for(int nl: nodes[next]){
                                if(nodes[nl].size() == midNeighbours){
                                    grid[i].push_back(nl);
                                    discovered.insert(nl);
                                }
                                else if(nodes[nl].size() <= edgeNeighbours && discovered.count(nl) == 0){
                                    grid.push_back({nl});
                                }
                            }
                        }
                        else if(nodes[next].size() == 2){
                            edgeNeighbours = 2;
                            midNeighbours = 3;

                            for(int nl: nodes[next]){
                                if(discovered.count(nl) == 0){
                                    grid[i].push_back(nl);
                                    discovered.insert(nl);
                                }
                            }
                            grid.push_back({-1});
                        }
                        next = grid[i][1];
                        break;
                    }
                }
            }
        }
    }



    map<int, array<int, 2>> references = {{1, {47,30}}, {2, {29,59}}, {3,{56,35}}, {2026,{0,0}}};
    map<int, array<int, 2>> actual;

    for(int i = 0; i < grid.size(); i++){
        for (int j = 0; j < grid[i].size(); j++){
            if(references.count(grid[i][j]) == 1){
                actual.insert({grid[i][j], {i,j}});
            }
        }
    }



    cout << actual[2026][0]<< ", " << actual[2026][1] << "\n";
    
    map<int, array<int, 2>> rotatedActual = actual;
    for(int i = 0; i < 4; i++){
        if(rotatedActual[2][0] - rotatedActual[1][0] == references[2][0] - references[1][0] && rotatedActual[2][1] - rotatedActual[1][1] == references[2][1] - references[1][1]){
            if (rotatedActual[3][0] - rotatedActual[1][0] == references[3][0] - references[1][0] && rotatedActual[3][1] - rotatedActual[1][1] == references[3][1] - references[1][1]){
                cout << rotatedActual[2026][0] + (-rotatedActual[1][0] + references[1][0]) << ", " <<  rotatedActual[2026][1] + (-rotatedActual[1][1] + references[1][1]) << "\n";
                break;
            }
        }        
        if(-rotatedActual[2][0] + rotatedActual[1][0] == references[2][0] - references[1][0] && rotatedActual[2][1] - rotatedActual[1][1] == references[2][1] - references[1][1]){
            if (-rotatedActual[3][0] + rotatedActual[1][0] == references[3][0] - references[1][0] && rotatedActual[3][1] - rotatedActual[1][1] == references[3][1] - references[1][1]){
                cout << -rotatedActual[2026][0] + (rotatedActual[1][0] + references[1][0]) << ", " <<  rotatedActual[2026][1] + (-rotatedActual[1][1] + references[1][1]) << "\n";
                break;
            }
        }
        int temp;
        for(auto r: rotatedActual){
            temp = r.second[0];
            rotatedActual[r.first][0] = -r.second[1];
            rotatedActual[r.first][1] = temp;
        }
    }

}