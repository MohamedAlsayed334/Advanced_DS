#include <iostream>
using namespace std;
/*
    Team Members:
    1. Mohamed Ahmed Arafat       (ID: 20242266)
    2. Mohamed AlSayed AbdAlHamed (ID: 20242268)
    3. Mohammed Tamer Salah       (ID: 20242272)
*/
template <typename Type, int Ord>
struct Node
{
    bool is_leaf;
    int num_keys;
    Type key[Ord];
    Node() : is_leaf(true), num_keys(0) {}
    virtual ~Node() {}
};

template <typename Type, int Ord>
struct InternalNode : Node<Type, Ord>
{
    Node<Type, Ord> *child[Ord + 1];
    InternalNode()
    {
        this->is_leaf = false;
        for (int i = 0; i <= Ord; ++i)
            child[i] = nullptr;
    }
};

template <typename Type, int Ord>
struct LeafNode : Node<Type, Ord>
{
};

template <typename Type, int Ord>
struct B_Tree
{
    Node<Type, Ord> *root;
    B_Tree() : root(nullptr) {}
    Node<Type, Ord> *childAt(Node<Type, Ord> *node, int i)
    {
        return static_cast<InternalNode<Type, Ord> *>(node)->child[i];
    }
    void destroy(Node<Type, Ord> *n)
    {
        if (!n)
            return;
        if (!n->is_leaf)
        {
            for (int i = 0; i <= n->num_keys; ++i)
                destroy(childAt(n, i));
        }
        delete n;
    }
    ~B_Tree() { destroy(root); }
    Node<Type, Ord> *search(Type key)
    {
        Node<Type, Ord> *current_node = root;
        while (current_node != nullptr)
        {
            int i = 0;
            while (i < current_node->num_keys && key > current_node->key[i])
            {
                i++;
            }
            if (i < current_node->num_keys && key == current_node->key[i])
            {
                return current_node;
            }
            if (current_node->is_leaf)
            {
                return nullptr;
            }
            InternalNode<Type, Ord> *internal_node = static_cast<InternalNode<Type, Ord> *>(current_node);
            current_node = internal_node->child[i];
        }
        return nullptr;
    }
    void DisplayInorder()
    {
        cout << "Inorder Traversal: ";
        inorder(root);
        cout << endl;
    }
    void inorder(Node<Type, Ord> *node)
    {
        if (node == nullptr)
        {
            return;
        }
        if (node->is_leaf)
        {
            for (int i = 0; i < node->num_keys; i++)
            {
                cout << node->key[i] << " ";
            }
        }
        else
        {
            InternalNode<Type, Ord> *internal_node = static_cast<InternalNode<Type, Ord> *>(node);
            for (int i = 0; i < node->num_keys; i++)
            {
                inorder(internal_node->child[i]);
                cout << node->key[i] << " ";
            }
            inorder(internal_node->child[node->num_keys]);
        }
    }
    void DisplayDFS()
    {
        cout << "Depth-First Search Traversal:\n";
        DFS(root);
        cout << endl;
    }
    void DFS(Node<Type, Ord> *node, int depth = 0)
    {
        if (node == nullptr)
        {
            return;
        }
        for (int i = 0; i < depth; i++)
        {
            cout << "  ";
        }
        cout << "[";
        for (int i = 0; i < node->num_keys; i++)
        {
            cout << node->key[i];
            if (i < node->num_keys - 1)
            {
                cout << ", ";
            }
        }
        cout << "]\n";
        if (!node->is_leaf)
        {
            InternalNode<Type, Ord> *internal_node = static_cast<InternalNode<Type, Ord> *>(node);
            for (int i = 0; i <= node->num_keys; i++)
            {
                DFS(internal_node->child[i], depth + 1);
            }
        }
    }
    void insertNonFull(Node<Type, Ord> *node, Type key)
    {
        if (node->is_leaf)
        {
            int i = node->num_keys - 1;
            while (i >= 0 && node->key[i] > key)
            {
                node->key[i + 1] = node->key[i];
                i--;
            }
            node->key[i + 1] = key;
            node->num_keys++;
            return;
        }

        int i = 0;
        while (i < node->num_keys && key > node->key[i])
        {
            i++;
        }
        InternalNode<Type, Ord> *internal_node = static_cast<InternalNode<Type, Ord> *>(node);
        insertNonFull(internal_node->child[i], key);

        // Split on the way back up, after the key has been inserted.
        if (internal_node->child[i]->num_keys == Ord)
        {
            splitChild(node, i, internal_node->child[i]);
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
        temp_node->num_keys = Ord - mid - 1;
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
            insertNonFull(root, key);
            if (root->num_keys == Ord)
            {
                InternalNode<Type, Ord> *parent_node = new InternalNode<Type, Ord>();
                parent_node->is_leaf = false;
                parent_node->num_keys = 0;
                parent_node->child[0] = root;
                splitChild(parent_node, 0, root);
                root = parent_node;
            }
        }
    }
    int minimumKeys()
    {
        return (Ord - 1) / 2;
    }
    Type getPredecessor(Node<Type, Ord> *node, int index)
    {
        Node<Type, Ord> *current = childAt(node, index);
        while (!current->is_leaf)
        {
            current = childAt(current, current->num_keys);
        }
        return current->key[current->num_keys - 1];
    }
    Type getSuccessor(Node<Type, Ord> *node, int index)
    {
        Node<Type, Ord> *current = childAt(node, index + 1);
        while (!current->is_leaf)
        {
            current = childAt(current, 0);
        }
        return current->key[0];
    }
    void fixChild(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        if (child_node->num_keys >= minimumKeys())
        {
            return;
        }

        if (idx > 0 && node->child[idx - 1]->num_keys > minimumKeys())
        {
            borrowFromPrev(node, idx);
        }
        else if (idx < node->num_keys && node->child[idx + 1]->num_keys > minimumKeys())
        {
            borrowFromNext(node, idx);
        }
        else if (idx > 0)
        {
            merge(node, idx - 1);
        }
        else
        {
            merge(node, idx);
        }
    }
    void deleteFromNode(Node<Type, Ord> *n, Type key)
    {
        if (n == nullptr)
        {
            return;
        }

        int i = 0;
        while (i < n->num_keys && key > n->key[i])
        {
            i++;
        }

        if (n->is_leaf)
        {
            if (i < n->num_keys && n->key[i] == key)
            {
                for (int j = i; j < n->num_keys - 1; j++)
                    n->key[j] = n->key[j + 1];
                n->num_keys--;
            }
            return;
        }

        InternalNode<Type, Ord> *internal_node = static_cast<InternalNode<Type, Ord> *>(n);
        if (i < n->num_keys && n->key[i] == key)
        {
            // Replace the internal key with its predecessor from the left subtree.
            Type predecessor = getPredecessor(n, i);
            n->key[i] = predecessor;
            deleteFromNode(internal_node->child[i], predecessor);
            fixChild(internal_node, i);
        }
        else
        {
            deleteFromNode(internal_node->child[i], key);
            fixChild(internal_node, i);
        }
    }
    void borrowFromPrev(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        Node<Type, Ord> *sibling_node = node->child[idx - 1];

        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *internal_child = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *internal_sibling = static_cast<InternalNode<Type, Ord> *>(sibling_node);
            for (int i = child_node->num_keys; i >= 0; i--)
                internal_child->child[i + 1] = internal_child->child[i];
            internal_child->child[0] = internal_sibling->child[sibling_node->num_keys];
        }

        for (int i = child_node->num_keys - 1; i >= 0; i--)
            child_node->key[i + 1] = child_node->key[i];
        child_node->key[0] = node->key[idx - 1];
        node->key[idx - 1] = sibling_node->key[sibling_node->num_keys - 1];
        child_node->num_keys++;
        sibling_node->num_keys--;
    }
    void borrowFromNext(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        Node<Type, Ord> *sibling_node = node->child[idx + 1];

        child_node->key[child_node->num_keys] = node->key[idx];
        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *internal_child = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *internal_sibling = static_cast<InternalNode<Type, Ord> *>(sibling_node);
            internal_child->child[child_node->num_keys + 1] = internal_sibling->child[0];
        }

        node->key[idx] = sibling_node->key[0];
        for (int i = 0; i < sibling_node->num_keys - 1; i++)
            sibling_node->key[i] = sibling_node->key[i + 1];
        if (!sibling_node->is_leaf)
        {
            InternalNode<Type, Ord> *internal_sibling = static_cast<InternalNode<Type, Ord> *>(sibling_node);
            for (int i = 0; i < sibling_node->num_keys; i++)
                internal_sibling->child[i] = internal_sibling->child[i + 1];
        }
        child_node->num_keys++;
        sibling_node->num_keys--;
    }
    void merge(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *left_node = node->child[idx];
        Node<Type, Ord> *right_node = node->child[idx + 1];

        left_node->key[left_node->num_keys] = node->key[idx];
        int left_count = left_node->num_keys + 1;
        for (int i = 0; i < right_node->num_keys; i++)
            left_node->key[left_count + i] = right_node->key[i];

        if (!left_node->is_leaf)
        {
            InternalNode<Type, Ord> *internal_left = static_cast<InternalNode<Type, Ord> *>(left_node);
            InternalNode<Type, Ord> *internal_right = static_cast<InternalNode<Type, Ord> *>(right_node);
            for (int i = 0; i <= right_node->num_keys; i++)
                internal_left->child[left_count + i] = internal_right->child[i];
        }

        left_node->num_keys += right_node->num_keys + 1;
        for (int i = idx; i < node->num_keys - 1; i++)
            node->key[i] = node->key[i + 1];
        for (int i = idx + 1; i < node->num_keys; i++)
            node->child[i] = node->child[i + 1];
        node->num_keys--;
        delete right_node;
    }
    void shrinkRoot()
    {
        if (root == nullptr || root->num_keys != 0)
        {
            return;
        }
        if (root->is_leaf)
        {
            delete root;
            root = nullptr;
        }
        else
        {
            Node<Type, Ord> *old_root = root;
            root = childAt(old_root, 0);
            delete old_root;
        }
    }
    void Delete(Type key)
    {
        if (root == nullptr)
        {
            return;
        }
        if (root->is_leaf)
        {
            deleteFromNode(root, key);
        }
        else
        {
            Delete(static_cast<InternalNode<Type, Ord> *>(root), key);
        }
        shrinkRoot();
    }
    void Delete(InternalNode<Type, Ord> *node, Type key)
    {
        if (node == nullptr)
        {
            return;
        }
        deleteFromNode(node, key);
        if (node == root)
        {
            shrinkRoot();
        }
    }
};

int main()
{
    B_Tree<int, 4> t1;

    t1.insert(1);
    t1.insert(5);
    t1.insert(0);
    t1.insert(4);
    t1.insert(3);
    t1.insert(2);

    t1.DisplayDFS();

    /*
    [1, 3]
      [0]
      [2]
      [4, 5]
    */

    t1.DisplayInorder(); // Inorder Traversal: 0 1 2 3 4 5

    B_Tree<char, 5> t;

    t.insert('G');
    t.insert('I');
    t.insert('B');
    t.insert('J');
    t.insert('C');
    t.insert('A');
    t.insert('K');
    t.insert('E');
    t.insert('D');
    t.insert('S');
    t.insert('T');
    t.insert('R');
    t.insert('L');
    t.insert('F');
    t.insert('H');
    t.insert('M');
    t.insert('N');
    t.insert('P');
    t.insert('Q');

    t.DisplayDFS();

    /*
    [K]
        [C, G]
            [A, B]
            [D, E, F]
            [H, I, J]
        [N, R]
            [L, M]
            [P, Q]
            [S, T]
    */

    t.DisplayInorder(); // Inorder Traversal: A B C D E F G H I J K L M N P Q R S T

    // Delete test: internal key, then the leftmost and rightmost leaves.
    B_Tree<int, 4> t2;
    for (int i = 0; i < 10; i++)
    {
        t2.insert(i);
    }
    t2.Delete(5);
    t2.Delete(0);
    t2.Delete(9);
    cout << "\nAfter deleting 5, 0 and 9:\n";
    t2.DisplayDFS();
    /*
    [3, 7]
      [1, 2]
      [4, 6]
      [8]
    */
    t2.DisplayInorder(); // Inorder Traversal: 1 2 3 4 6 7 8

    return 0;
}

/* old Doctor testcases: 2022
int main()
{
    // Construct a BTree of order 3, which stores int data
    BTree<int,3> t1;

    t1.Insert(1);
    t1.Insert(5);
    t1.Insert(0);
    t1.Insert(4);
    t1.Insert(3);
    t1.Insert(2);

    t1.Print(); // Should output the following on the screen:


    1,4
      0
      2,3
      5


    // Construct a BTree of order 5, which stores char data
    BTree<char,5> t;

    // Look at the example in our lecture:
    t.Insert('G');
    t.Insert('I');
    t.Insert('B');
    t.Insert('J');
    t.Insert('C');
    t.Insert('A');
    t.Insert('K');
    t.Insert('E');
    t.Insert('D');
    t.Insert('S');
    t.Insert('T');
    t.Insert('R');
    t.Insert('L');
    t.Insert('F');
    t.Insert('H');
    t.Insert('M');
    t.Insert('N');
    t.Insert('P');
    t.Insert('Q');

    t.Print(); // Should output the following on the screen:


    K
      C,G
        A,B
        D,E,F
        H,I,J
      N,R
        L,M
        P,Q
        S,T


    return 0;
}
*/