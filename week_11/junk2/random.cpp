#include <iostream>

int main(int argc, char const *argv[])
{
    std::cout << (24062272ul*6897823ul) << std::endl;
    int m,a,c;
    std::cout << "m: ";
    std::cin >> m;
    std::cout << "a: ";
    std::cin >> a;
    std::cout << "c: ";
    std::cin >> c;
    int x = 1;
    for(int i = 1; i <= m; i++){
        std::cout << i << ": " << x << std::endl;
        x = (a*x + c) % m;
        if(x == 1){
            std::cout << "m: ";
            std::cin >> m;
            std::cout << "a: ";
            std::cin >> a;
            std::cout << "c: ";
            std::cin >> c;
            std::cout << "i: ";
            std::cin >> i;
        }
    }
    return 0;
}
