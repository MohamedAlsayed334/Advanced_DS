#include <iostream>
using namespace std;

template <typename T, int order>
struct Node
{
    T keys[order]; // Array of keys
    int numKeys;   // Current number of keys
    bool isLeaf;   // True if leaf node
};

template <typename T, int order>
struct LeafNode : public Node<T, order>
{
};

template <typename T, int order>
struct InternalNode : public Node<T, order>
{
    Node<T, order> *children[order + 1]; // Array of child pointers
};