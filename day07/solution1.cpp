#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <any>
#include <map>
#include <variant>
#include <vector>
using namespace std;

// Find the coordinates of the shovel
class At{
    public:
        int x;
        int y;
};
class From{
    public:
        int x;
        int y;
        string from;
    };
class Between{
    public:
        string a;
        string b;
};
int main()
{

    using InstructionType = variant<At, From, Between>;
    map<string, InstructionType> instructions;
    ifstream inputFile("input.txt");

    string line;
    while (getline(inputFile, line)) {
        if(line.find("is at") != string::npos){
            At tmp;
            tmp.x = stoi(line.substr(line.find("is at") + 5, line.find(",") - (line.find("is at") + 5)));
            tmp.y = stoi(line.substr(line.find(",") + 1));
            instructions.insert({line.substr(0, line.find(" ")), tmp});
        }
        else if (line.find(" from ") != string::npos){
            From tmp;

            tmp.x = stoi(line.substr(line.find(" is ") + 4, line.find(",") - (line.find(" is ") + 4)));
            tmp.y = stoi(line.substr(line.find(",") + 1, line.find(" from") - (line.find(",") + 1)));
            tmp.from = line.substr(line.find(" from ") + 6);
            instructions.insert({line.substr(0, line.find(" is ")), tmp});
        }
        else if(line.find(" between ") != string::npos){
            Between tmp;
            tmp.a = line.substr(line.find(" between ") + 9, line.find(" and") - (line.find(" between ") + 9));
            tmp.b = line.substr(line.find(" and ") + 5);

            instructions.insert({line.substr(0, line.find(" is ")), tmp});
        }
    }
    inputFile.close();
 
    map<string, vector<int>> discovered;
    set<string> newlyDiscovered;

    bool updated = true;
    for(auto& i: instructions){
        if (i.first == "SHOVEL"){
            newlyDiscovered.insert(i.first);         
            if(holds_alternative<From>(i.second)){
                From& obj = get<From>(i.second);
                newlyDiscovered.insert(obj.from);
            }
            else if(holds_alternative<Between>(i.second)){
                Between& obj = get<Between>(i.second);
                newlyDiscovered.insert(obj.a);
                newlyDiscovered.insert(obj.b);
            }
        }
    }
    set<string> toRemove;
    while(updated){
        updated = false;
        for(string i: newlyDiscovered){
            if (discovered.count(i) ==0){
                if(holds_alternative<At>(instructions[i])){
                    At& obj = get<At>(instructions[i]);
                    vector<int> c; c.push_back(obj.x); c.push_back(obj.y);
                    discovered.insert({i, c});
                    toRemove.insert(i);
                }    
                else if(holds_alternative<From>(instructions[i])){
                    From& obj = get<From>(instructions[i]);
                    if(discovered.count(obj.from) == 0){
                        if(newlyDiscovered.insert(obj.from).second == true){
                            updated = true;
                        }
                    }
                    else{
                        vector<int> c; c.push_back(discovered[obj.from][0] + obj.x); c.push_back(discovered[obj.from][1] + obj.y);
                        discovered.insert({i, c});
                        toRemove.insert(i);
                        updated = true;
                    }
                }
                else if(holds_alternative<Between>(instructions[i])){
                    Between& obj = get<Between>(instructions[i]);
                    if(discovered.count(obj.a) == 0){
                        if(newlyDiscovered.insert(obj.a).second == true){
                            updated = true;
                        }
                    }
                    if(discovered.count(obj.b) == 0){
                        if(newlyDiscovered.insert(obj.b).second == true){
                            updated = true;
                        }                    
                    }
                    else if(discovered.count(obj.a) == 1){
                        vector<int> c; c.push_back((discovered[obj.a][0] + discovered[obj.b][0]) /2  ); c.push_back((discovered[obj.a][1] + discovered[obj.b][1]) /2  );
                        discovered.insert({i, c});
                        toRemove.insert(i);
                        updated = true;
                    }
                }
            }
        }
        for(string r: toRemove){
            newlyDiscovered.erase(r);
        }
    }

    cout << discovered["SHOVEL"][0] << ", " <<discovered["SHOVEL"][1] << "\n";
}