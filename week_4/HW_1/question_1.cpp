#include <iostream>
#include <vector>
#include <cmath>
#include "binary_search.h"
using std::vector, std::cout, std::endl;

bool divBy12_On2(vector<int> vec){
    if(vec.size() < 2) return false;
    for(int i = 0; i < vec.size(); i++){
        for(int j = i+1; j < vec.size(); j++){
            if((vec.at(i) * vec.at(j))%12 == 0) return true;
        }
    }
    return false;
}
// 3n(n+1)/2+ 1
// O(1) best case
// O(n^2) worst case

bool divBy12_On(vector<int> vec){
    bool div4 = false, div3 = false, div2 = false, div6 = false;
    if(vec.size() < 2) return false;
    for(int i = 0; i < vec.size(); i++){
        if(vec.at(i)%3 == 0 && div4 == true) return true;
        if(vec.at(i)%6 == 0 && div2 == true) return true;
        if(vec.at(i)%12 == 0) return true;
        if(vec.at(i)%2 == 0){
            div2 = true;
            if(div6 == true) return true;
            if(vec.at(i)%4 == 0){
                div4 = true;
                if(div3) return true;
            }
        }
        if(vec.at(i)%3 == 0){
            div3 = true;
            if(vec.at(i)%6 == 0) div6 = true;
        }
    }
    return false;
}
// 21n + 5


int main(int argc, char const *argv[])
{
    /*cout << "input size: " << endl;
    int size = 1, inputVal = 0;
    std::cin >> size;
    vector<int> vec;
    for(int i = 0; i < size; i++){
        cout << "input number: " << endl;
        std::cin >> inputVal;
        vec.push_back(inputVal);
    }
    cout << "vec: " ;
    for(int i = 0; i < vec.size(); i++){
        cout << vec.at(i) << " ";
    }*/
    vector<int> vec;
    //cout << argc << endl;
    int x = 0,s = 0;
    for(int j = 0; argv[1][j] != '\0'; j++){
        s++;
    }
    for(int j = 0; j < s; j++){
        x += (argv[1][j]-48) * std::pow(10,s-j-1);
    }
    for(int i = 0; i < x; i++){
        vec.push_back(x-i);
    }
    cout << "vec size: " << vec.size() << endl;
    /*
    cout << "[ ";
    for(int i = 1; i < argc; i++){
        x = 0; s = 0;
        for(int j = 0; argv[i][j] != '\0'; j++){
            s++;
        }
        for(int j = 0; j < s; j++){
            //cout << "[" << argv[i][j] << "]";
            x += (argv[i][j]-48) * std::pow(10,s-j-1);
        }
        vec.push_back(x);
        cout << x << " ";
    }
    cout << "]" << endl;
    */
    //cout << "O(n^2) " << (divBy12_On2(vec)? "true":"false") << "\nO(n) " << (divBy12_On(vec)? "true":"false") <<endl;
    cout << "search value: ";
    std::cin >> x;
    cout << endl;
    unsigned int comp = 0;
    s = Binary_Search(vec,x,comp);
    cout << "value: vec[" << s << "] = " << ((s == -1)? (-1):(vec.at(s))) << endl;
    cout << comp << " comparisons " << endl;

    return 0;
}