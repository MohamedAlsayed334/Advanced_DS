#include <iostream>
using namespace std;

template <typename Type, int Ord>
struct Node
{
    bool is_leaf;
    int num_keys;
    Type key[Ord];
};

template <typename Type, int Ord>
struct InternalNode : Node<Type, Ord> { Node<Type, Ord> *child[Ord + 1]; };

template <typename Type, int Ord>
struct LeafNode : Node<Type, Ord> {};

template <typename Type, int Ord>
struct B_Tree
{
    Node<Type, Ord> *root;

    B_Tree() : root(nullptr) {}

    void insert(Type key)
    {
        if (root == nullptr)
        {
            LeafNode<Type, Ord> *leaf_node = new LeafNode<Type, Ord>();
            leaf_node->is_leaf = true;
            leaf_node->num_keys = 1;
            leaf_node->key[0] = key;
            root = leaf_node;
        }
        else
        {
            if (root->num_keys == Ord - 1)
            {
                InternalNode<Type, Ord> *parent_node = new InternalNode<Type, Ord>();
                parent_node->is_leaf = false;
                parent_node->num_keys = 0;
                parent_node->child[0] = root;
                splitChild(parent_node, 0, root);
                int i = 0;
                if (parent_node->key[0] < key) { i++; }
                insertNonFull(parent_node->child[i], key);
                root = parent_node;
            }
            else { insertNonFull(root, key); }
        }
    }

    void insertNonFull(Node<Type, Ord> *node, Type key)
    {
        int i = node->num_keys - 1;
        if (node->is_leaf)
        {
            while (i >= 0 && node->key[i] > key)
            {
                node->key[i + 1] = node->key[i];
                i--;
            }
            node->key[i + 1] = key;
            node->num_keys++;
        }
        else
        {
            while (i >= 0 && node->key[i] > key) { i--; }
            i++;
            InternalNode<Type, Ord> *new_node = static_cast<InternalNode<Type, Ord> *>(node);
            if (new_node->child[i]->num_keys == Ord - 1)
            {
                splitChild(node, i, new_node->child[i]);
                if (node->key[i] < key) { i++; }
            }
            insertNonFull(new_node->child[i], key);
        }
    }

    void splitChild(Node<Type, Ord> *node, int index, Node<Type, Ord> *child_node)
    {
        Node<Type, Ord> *temp_node;
        if (child_node->is_leaf)
        {
            temp_node = new LeafNode<Type, Ord>();
            temp_node->is_leaf = true;
        }
        else
        {
            temp_node = new InternalNode<Type, Ord>();
            temp_node->is_leaf = false;
        }
        int mid = (Ord - 1) / 2;
        temp_node->num_keys = (Ord - 1) - mid - 1;
        for (int i = 0; i < temp_node->num_keys; i++)
        {
            temp_node->key[i] = child_node->key[i + mid + 1];
        }
        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *new_node = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *sibling_node = static_cast<InternalNode<Type, Ord> *>(temp_node);
            for (int i = 0; i <= temp_node->num_keys; i++)
            {
                sibling_node->child[i] = new_node->child[i + mid + 1];
            }
        }
        child_node->num_keys = mid;
        InternalNode<Type, Ord> *parent_node = static_cast<InternalNode<Type, Ord> *>(node);
        for (int i = parent_node->num_keys; i >= index + 1; i--)
        {
            parent_node->child[i + 1] = parent_node->child[i];
        }
        parent_node->child[index + 1] = temp_node;
        for (int i = parent_node->num_keys - 1; i >= index; i--)
        {
            parent_node->key[i + 1] = parent_node->key[i];
        }
        parent_node->key[index] = child_node->key[mid];
        parent_node->num_keys++;
    }
};
