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

    B_Tree() : root(nullptr) {}

    void insert(Type k)
    {
        if (root == nullptr)
        {
            LeaveNode<Type, Ord> *leaf = new LeaveNode<Type, Ord>();
            leaf->is_leaf = true;
            leaf->num_keys = 1;
            leaf->key[0] = k;
            root = leaf;
        }
        else
        {
            if (root->num_keys == Ord)
            {
                IntervalNode<Type, Ord> *parent = new IntervalNode<Type, Ord>();
                parent->is_leaf = false;
                parent->num_keys = 0;
                parent->child[0] = root;
                
                splitChild(parent, 0, root);
                
                int i = 0;
                if (parent->key[0] < k)
                    i++;
                
                insertNonFull(parent->child[i], k);
                
                root = parent;
            }
            else
            {
                insertNonFull(root, k);
            }
        }
    }
};
