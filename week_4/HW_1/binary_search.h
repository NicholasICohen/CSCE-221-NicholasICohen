#include <iostream>
#include <vector>

using std::vector;

template<class T>
int Binary_Search(vector<T> &v, T x, unsigned int &num_comp) {
    int mid, low = 0;
    int high = (int) v.size()-1;
    while (low < high) {
        mid = (low+high)/2;
        if (num_comp++, v[mid] > x) low = mid+1;
        else high = mid;
    }
    if (num_comp++, x == v[low]) return low; //OK: found
    return -1;//not found
}