#include <iostream>

int main(int argc, char const *argv[])
{
    unsigned int e = 217;
    unsigned long long n =  24062272ull*6897822ull;
    std::cout << "params:\ne: " << e << "\nn: " << n <<std::endl;
    for(unsigned long long x = 1ull; x < n; x++){
        std::cout << x << " : " << e*x << std::endl;
        if((e*x)%n == 0ull){
            std::cout << "inverse modulo: " << x << std::endl;
            break;
        }
    }
    std::cout << "done." << std::endl;
    return 0;
}
