#include <iostream>
using namespace std;

template<typename Type, int Ord>
struct Node
{
    bool is_leaf;
    int num_keys;
    Type key[Ord];
};

template<typename Type, int Ord>
struct IntervalNode : Node<Type, Ord>
{
    Node<Type, Ord>* child[Ord+1];
};

template<typename Type, int Ord>
struct LeaveNode : Node<Type, Ord>
{
};

template<typename Type, int Ord>
struct B_Tree
{
    Node<Type, Ord>* root;
};
