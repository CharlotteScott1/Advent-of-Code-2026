#include <iostream>
#include <string>
#include <iterator>
using namespace std;

// find the substring from passwordStart after following the pattern
int main()
{
    string seed = "mrsnwqfb";
    long long int passwordStart= 1631;
    int passwordLength =16;
    int len = 0;
    long long int i = 1;
    while(len < passwordStart + passwordLength){
        seed.append(make_reverse_iterator(seed.begin() +i),make_reverse_iterator(seed.begin() ));
        seed = seed.substr(1, seed.length());
        len += i;
        i++;
    }
    cout<< seed.substr(passwordStart-i,passwordLength) <<"\n";
}