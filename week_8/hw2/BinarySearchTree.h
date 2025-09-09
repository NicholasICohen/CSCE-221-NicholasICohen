#pragma once

#include <functional> // std::less
#include <iostream>
#include <queue> // std::queue
#include <utility> // std::pair
#include <iostream>

template <typename K, typename V, typename Comparator = std::less<K>>
class BinarySearchTree
{
  public:
    using key_type        = K;
    using value_type      = V;
    using key_compare     = Comparator;
    using pair            = std::pair<key_type, value_type>;
    using pointer         = pair*;
    using const_pointer   = const pair*;
    using reference       = pair&;
    using const_reference = const pair&;
    using difference_type = ptrdiff_t;
    using size_type       = size_t;

  private:
    struct BinaryNode
    {
        pair element;
        BinaryNode *left;
        BinaryNode *right;

        BinaryNode( const_reference theElement, BinaryNode *lt = nullptr, BinaryNode *rt = nullptr )
          : element{ theElement }, left{ lt }, right{ rt } { }
        
        BinaryNode( pair && theElement, BinaryNode *lt = nullptr, BinaryNode *rt = nullptr )
          : element{ std::move( theElement ) }, left{ lt }, right{ rt } { }
    };

    using node           = BinaryNode;
    using node_ptr       = node*;
    using const_node_ptr = const node*;

    node_ptr _root;
    size_type _size;
    key_compare comp;

  public:
    BinarySearchTree() {
        _root = nullptr;
        _size = 0;
        comp = key_compare();
    }
    BinarySearchTree( const BinarySearchTree & rhs ) {
        _size = rhs._size;
        comp = rhs.comp;
        if(rhs._root == nullptr) {
            _root = nullptr;
            return;
        }
        _root = clone(rhs._root);
    }
    BinarySearchTree( BinarySearchTree && rhs ) {
        _root = rhs._root;
        _size = std::move(rhs._size);
        comp = std::move(rhs.comp);
        rhs._root = nullptr;
        rhs._size = 0;
    }
    ~BinarySearchTree() {
        if(_root != nullptr) clear();
        _root = nullptr;
        //comp = key_compare();
    }

    const_reference min() const { return min( _root )->element; }
    const_reference max() const { return max( _root )->element; }
    const_reference root() const {
        return _root->element;
    }
    bool contains( const key_type & x ) const { return contains( x, _root ); }
    value_type & find( const key_type & key ) { return find( key, _root )->element.second; }
    const value_type & find( const key_type & key ) const { return find( key, _root )->element.second; }
    bool empty() const {
        return _size == 0;
    }
    size_type size() const {
        return _size;
    }

    void clear() {
        if (_root != nullptr) clear( _root );
        _size = 0;
    }
    void insert( const_reference x ) {
        if(_root == nullptr && _size == 0){
            _root = new node(x);
            _size++;
            return;
        }
        insert( x, _root );
    }
    void insert( pair && x ) {
        if(_root == nullptr && _size == 0){
            _root = new node(std::move(x));
            _size++;
            return;
        }
        insert( std::move( x ), _root );
    }
    void erase( const key_type & x ) {
        if(_root == nullptr) return;
        erase(x, _root);
        //_size--;
    }

    BinarySearchTree & operator=( const BinarySearchTree & rhs ) {
        if(&rhs == this) return *this;
        if(_root != nullptr) clear( _root);
        _size = rhs._size;
        if(rhs._root == nullptr) return *this;
        _root = clone(rhs._root);
        return *this;
    }
    BinarySearchTree & operator=( BinarySearchTree && rhs ) {
        if(&rhs == this) return *this;
        if(_root != nullptr) clear( _root);
        _size = std::move(rhs._size);
        if(rhs._root == nullptr) return *this;
        _root = std::move(rhs._root);
        rhs._root = nullptr;
        rhs._size = 0;
        return *this;
    }

  private:
    void insert( const_reference x, node_ptr & t ) {

        if(comp(x.first,t->element.first)){
            if(t->left == nullptr) {
                t->left = new node(x);
                _size++;
                return;
            }
            insert(x,t->left);
        }
        else if(comp(t->element.first, x.first)){
            if(t->right == nullptr) {
                t->right = new node(x);
                _size++;
                return;
            }
            insert(x,t->right);
        }
        else{
            t->element = x;
            return;
        }
    }

    void insert( pair && x, node_ptr & t ) {
        if(comp(x.first,t->element.first)){
            if(t->left == nullptr) {
                t->left = new node(std::move(x));
                _size++;
                return;
            }
            insert(std::move(x),t->left);
        }
        else if(comp(t->element.first,x.first)){
            if(t->right == nullptr) {
                t->right = new node(std::move(x));
                _size++;
                return;
            }
            insert(std::move(x),t->right);
        }
        else{
            t->element = std::move(x);
            return;
        }
    }

    void peek(node_ptr t){
        if(t == nullptr) return;
        peek(t->left);
        std::cout << t->element.first << std::endl;
        peek(t->right);
    }

    void erase( const key_type & x, node_ptr & t ) {
        node_ptr n_par = parent(x,t);
        if(n_par == nullptr){
            if(!comp(x,_root->element.first) && !comp(_root->element.first,x)){
                _size--;
                node_ptr n = _root;
                if (n->right == nullptr){
                    if (n->left == nullptr){
                        delete n;
                        return;
                    }
                    _root = n->left;
                    delete n;
                }
                else if (n->left == nullptr){
                    _root = n->right;
                    delete n;
                }
                else{
                    min(n->right)->left = n->left;
                    _root = n->right;
                    delete n;
                }
            }
            return;
        }
        node_ptr n = find(x,n_par);
        if (n == nullptr) {
            std::cout << "n: " << x << std::endl;
            peek(t);
            return;
        }
        _size--;
        bool comp_res = comp(n_par->element.first,n->element.first);
        if (n->right == nullptr){
            if (n->left == nullptr){
                comp_res? n_par->right = nullptr : n_par->left = nullptr;
                delete n;
                return;
            }
            (comp_res? n_par->right : n_par->left) = n->left;
            delete n;
        }
        else if (n->left == nullptr){
            (comp_res? n_par->right : n_par->left) = n->right;
            delete n;
        }
        else{
            min(n->right)->left = n->left;
            (comp_res? n_par->right : n_par->left) = n->right;
            delete n;
        }
    }

    node_ptr min( node_ptr t ){
        if (t == nullptr){
            return nullptr;
        }
        while(t->left != nullptr){
            t = t->left;
        }
        return t;
    }
    node_ptr max( node_ptr t ){
        if (t == nullptr){
            return nullptr;
        }
        while(t->right != nullptr){
            t = t->right;
        }
        return t;
    }

    const_node_ptr min( const_node_ptr t ) const {
        if (t == nullptr){
            return nullptr;
        }
        while(t->left != nullptr){
            t = t->left;
        }
        return t;
    }
    const_node_ptr max( const_node_ptr t ) const {
        if (t == nullptr){
            return nullptr;
        }
        while(t->right != nullptr){
            t = t->right;
        }
        return t;
    }

    bool contains( const key_type & x, const_node_ptr t ) const {
        while(t != nullptr){
            if(comp(x, t->element.first)){
                t = t->left;
            }
            else if(comp(t->element.first, x)){
                t = t->right;
            }
            else{//first == x
                return true;
            }
        }
        return false;
    }
    node_ptr find( const key_type & key, node_ptr t ) {
        while(t != nullptr){
            if(comp(key, t->element.first)){
                t = t->left;
            }
            else if(comp(t->element.first, key)){
                t = t->right;
            }
            else{//first == key
                return t;
            }
        }
        return nullptr;
    }

    node_ptr parent( const key_type & key, node_ptr t ) {
        node_ptr t_par = nullptr;
        while(t != nullptr){
            if(comp(key, t->element.first)){
                t_par = t;
                t = t->left;
            }
            else if(comp(t->element.first, key)){
                t_par = t;
                t = t->right;
            }
            else{//first == key
                return t_par;
            }
        }
        return nullptr;
    }

    const_node_ptr find( const key_type & key, const_node_ptr t ) const {
        while(t != nullptr){
            if(comp(key, t->element.first)){
                t = t->left;
            }
            else if(comp(t->element.first, key)){
                t = t->right;
            }
            else{//first == key
                return t;
            }
        }
        return nullptr;
    }

    void clear( node_ptr & t ) {
        if(t == nullptr) return;
        if(t->right != nullptr){
            clear(t->right);
            t->right = nullptr;
        }
        if(t->left != nullptr){
            clear(t->left);
            t->left = nullptr;
        }
        delete t;
        t = nullptr;
    }
    
    node_ptr clone ( const_node_ptr t ) const {
        node * cNode = new node(t->element,nullptr,nullptr);
        if(t->right != nullptr){
            cNode->right = clone(t->right);
        }
        if(t->left != nullptr){
            cNode->left = clone(t->left);
        }
        return cNode;
    }

  public:
    template <typename KK, typename VV, typename CC>
    friend void printLevelByLevel( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out );

    template <typename KK, typename VV, typename CC>
    friend std::ostream& printNode(std::ostream& o, const typename BinarySearchTree<KK, VV, CC>::node& bn);

    template <typename KK, typename VV, typename CC>
    friend void printTree( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out );

    template <typename KK, typename VV, typename CC>
    friend void printTree(typename BinarySearchTree<KK, VV, CC>::const_node_ptr t, std::ostream & out, unsigned depth );

    template <typename KK, typename VV, typename CC>
    friend void vizTree(
        typename BinarySearchTree<KK, VV, CC>::const_node_ptr node, 
        std::ostream & out,
        typename BinarySearchTree<KK, VV, CC>::const_node_ptr prev
    );

    template <typename KK, typename VV, typename CC>
    friend void vizTree(
        const BinarySearchTree<KK, VV, CC> & bst, 
        std::ostream & out
    );
};

template <typename KK, typename VV, typename CC>
std::ostream& printNode(std::ostream & o, const typename BinarySearchTree<KK, VV, CC>::node & bn) {
    return o << '(' << bn.element.first << ", " << bn.element.second << ')';
}

template <typename KK, typename VV, typename CC>
void printLevelByLevel( const BinarySearchTree<KK, VV, CC>& bst, std::ostream & out = std::cout ) {
    using node = typename BinarySearchTree<KK, VV, CC>::node;
    using node_ptr = typename BinarySearchTree<KK, VV, CC>::node_ptr;
    using const_node_ptr = typename BinarySearchTree<KK, VV, CC>::const_node_ptr;
    
    if(bst._root == nullptr) return;
    std::queue<node_ptr> nQueue;
    nQueue.push(bst._root);
    bool nodeNext = true;
    size_t lSize;
    node_ptr cNode;
    while(nodeNext){
        nodeNext = false;
        lSize = nQueue.size();
        for(size_t i = 0; i < lSize; ++i){
            cNode = nQueue.front();
            nQueue.pop();
            if(cNode != nullptr){
                out << "(" << cNode->element.first << ", " << cNode->element.second << ") ";
                nodeNext = (cNode->right != nullptr) || (cNode->left != nullptr) || nodeNext;
                nQueue.push(cNode->left);
                nQueue.push(cNode->right);
            }
            else{
                out << "null ";
                nQueue.push(nullptr);
                nQueue.push(nullptr);
            }
        }
        out << "\n";
    }
}

template <typename KK, typename VV, typename CC>
void printTree( const BinarySearchTree<KK, VV, CC> & bst, std::ostream & out = std::cout ) { printTree<KK, VV, CC>(bst._root, out ); }

template <typename KK, typename VV, typename CC>
void printTree(typename BinarySearchTree<KK, VV, CC>::const_node_ptr t, std::ostream & out, unsigned depth = 0 ) {
    if (t != nullptr) {
        printTree<KK, VV, CC>(t->right, out, depth + 1);
        for (unsigned i = 0; i < depth; ++i)
            out << '\t';
        printNode<KK, VV, CC>(out, *t) << '\n';
        printTree<KK, VV, CC>(t->left, out, depth + 1);
    }
}

template <typename KK, typename VV, typename CC>
void vizTree(
    typename BinarySearchTree<KK, VV, CC>::const_node_ptr node, 
    std::ostream & out,
    typename BinarySearchTree<KK, VV, CC>::const_node_ptr prev = nullptr
) {
    if(node) {
        std::hash<KK> khash{};

        out << "\t" "node_" << (uint32_t) khash(node->element.first)
            << "[label=\"" << node->element.first 
            << " [" << node->element.second << "]\"];" << std::endl;
        
        if(prev)
            out << "\tnode_" << (uint32_t) khash(prev->element.first) <<  " -> ";
        else
            out << "\t";
        
        out << "node_" << (uint32_t) khash(node->element.first) << ";" << std::endl;
    
        vizTree<KK, VV, CC>(node->left, out, node);
        vizTree<KK, VV, CC>(node->right, out, node);
    }
}

template <typename KK, typename VV, typename CC>
void vizTree(
    const BinarySearchTree<KK, VV, CC> & bst, 
    std::ostream & out = std::cout
) {
    out << "digraph Tree {" << std::endl;
    vizTree<KK, VV, CC>(bst._root, out);
    out << "}" << std::endl;
}
