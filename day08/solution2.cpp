#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <algorithm>
#include <map>
using namespace std;


// find the substring from passwordStart after following the pattern
int main()
{
    string seed = "mrsnwqfb";
    long long int passwordStart= 100000000001631;
    int passwordLength =16;
    int baseLength = seed.length();
    int len = baseLength;
    long long int i = 1;
    

    map<int, long long int> indexes;


    
    long long int triangle = 10;
    long long int targetRange =  passwordStart + passwordLength;
    
    while(baseLength + ((triangle*(triangle + 1))/2) < targetRange){
        triangle++;
    }

    cout << "triangle: "<< triangle << "\n";

    targetRange =  triangle + passwordLength + baseLength;
    i = 0;
    while(len <  targetRange*2){
        seed.append(make_reverse_iterator(seed.begin() +i+i + 1),make_reverse_iterator(seed.begin() +i));
        len += i;
        i++;
    }


    seed = seed.substr(triangle ,triangle);
    reverse(seed.begin(), seed.end());
    string seed2 = seed.substr(triangle -1,triangle -1);
    reverse(seed2.begin(), seed2.end());


    seed = seed2 + seed;
    triangle --;
    long long int startOfSeed = baseLength + ((triangle*(triangle + 1))/2);

    cout<< seed.substr(passwordStart-startOfSeed+1, passwordLength) <<"\n";
}