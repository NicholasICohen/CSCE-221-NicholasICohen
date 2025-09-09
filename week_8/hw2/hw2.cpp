#include <list>
#include <vector>
#include <iostream>

using std::cout, std::endl;

std::list<int> intersection(const std::list<int>& l1, const std::list<int>& l2) {
    std::list<int> l3;
    for(auto iter = l1.begin(); iter != l1.end(); iter++){
        for(auto iter2 = l2.begin(); iter2 != l2.end(); iter2++){
            if(*iter == *iter2){
                l3.push_back(*iter);
                break;
            }
        }
    }
    return l3;
}

template<typename T>
struct Node {
  Node* next;
  T obj;

  Node(T obj, Node* next = nullptr)
    : obj(obj), next(next)
  { }
};

template<typename T>
int count_nodes(Node<T> * t) {
    int n = 0;
    while(t != nullptr){
        ++n;
        t = t->next;
    }
    return n;
}

//template<typename T>
int find_max_value(std::vector<int> vec, int i = 0 , int max = -2147483648) {
    return (i < vec.size())? find_max_value(vec,++i,(vec.at(i)>max)? vec.at(i):max):max;
}

template<typename T>
void print_nodes(Node<T> * t) {
    //int n = 0;
    while(t != nullptr){
        cout << t->obj << " -> ";// << endl;
        t = t->next;
    }
    cout << "nullptr" << endl; 
    //return n;
}

template<typename T>
void printList(const std::list<T>& lst){
    std::cout << "[ ";
    for(auto iter = lst.begin(); iter != lst.end(); iter++){
        std::cout << *iter << " ";// << std::endl;
    }
    std::cout << "]" << std::endl;
}

template<typename T>
void printVec(const std::vector<T>& vec){
    std::cout << "[ ";
    for(auto iter = vec.begin(); iter != vec.end(); iter++){
        std::cout << *iter << " ";// << std::endl;
    }
    std::cout << "]" << std::endl;
}

template<typename T>
struct Node2 {
  Node2<T>* left;
  Node2<T>* right;
  T obj;

  Node2(T o, Node2<T>* l = nullptr, Node2<T>* r = nullptr)
    : obj(o), left(l), right(r)
  { }
};

template<typename T>
int count_filled_nodes(const Node2<T>* node) {
    if(node == nullptr) return 0;
	return (node->left == nullptr || node->right == nullptr)? count_filled_nodes(node->left)+count_filled_nodes(node->right):1+count_filled_nodes(node->left)+count_filled_nodes(node->right);
}

int main(int argc, char const *argv[])
{
    /*
    std::list<int> l1, l2, l3;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);
    l1.push_back(5);
    l1.push_back(6);
    l1.push_back(7);

    std::cout << "list 1: ";
    printList(l1);
    
    //l2.push_back(0);
    //l2.push_back(3);
    //l2.push_back(5);
    //l2.push_back(-1);
    //l2.push_back(7);
    //l2.push_back(15);

    std::cout << "list 2: ";
    printList(l2);

    l3 = intersection(l1,l2);

    std::cout << "list 3: ";
    printList(l3);
    */
    /*
    Node<int>* ll = new Node<int>(1,new Node<int>(2,new Node<int>(3,new Node<int>(4,new Node<int>(5,new Node<int>(6,nullptr)))))); 
    print_nodes(ll);
    cout << "size: " << count_nodes(ll) << endl;
    Node<int>* nn = nullptr;
    print_nodes(nn);
    cout << "size: " << count_nodes(nn) << endl;
    */
    /*
    std::vector<int> v1;
    v1.push_back(1);
    v1.push_back(2);
    v1.push_back(3);
    v1.push_back(4);
    v1.push_back(5);
    v1.push_back(6);
    v1.push_back(7);
    v1.push_back(4);
    v1.push_back(6);
    v1.push_back(1);
    cout << "v1: ";
    printVec(v1);
    cout << "size: " << find_max_value(v1) << "\nv2: ";
    std::vector<int> v2;
    v2.push_back(7);
    v2.push_back(1);
    v2.push_back(2);
    v2.push_back(8);
    v2.push_back(5);
    v2.push_back(12);
    printVec(v2);
    cout << "size: " << find_max_value(v2) << endl;
    */

    Node2<int> * bTree = new Node2<int>(4,new Node2<int>(2,nullptr,new Node2<int>(9,new Node2<int>(1),new Node2<int>(3))),new Node2<int>(5,nullptr,new Node2<int>(0,new Node2<int>(3),new Node2<int>(7))));
    cout << "2 node: " << count_filled_nodes(bTree) <<endl;
    return 0;
}
