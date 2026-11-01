/*
Team Members:
1. Mohamed Ahmed Arafat       (ID: 20242266)
2. Mohamed AlSayed AbdAlHamed (ID: 20242268)
3. Mohammed Tamer Salah       (ID: 20242272)
*/
#include <iostream>
using namespace std;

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
struct LeafNode : Node<Type, Ord>{};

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
        if (!n) return;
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
        Node<Type, Ord> *curr = root;
        while (curr != nullptr)
        {
            int i = 0;
            while (i < curr->num_keys)
            {
                if (key <= curr->key[i]) break;
                i++;
            }
            if (i < curr->num_keys)
            {
                if (key == curr->key[i]) return curr;
            }
            if (curr->is_leaf) return nullptr;
            InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(curr);
            curr = in_node->child[i];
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
        if (node == nullptr) return;
        if (node->is_leaf)
        {
            for (int i = 0; i < node->num_keys; i++)
                cout << node->key[i] << " ";
        }
        else
        {
            InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(node);
            for (int i = 0; i < node->num_keys; i++)
            {
                inorder(in_node->child[i]);
                cout << node->key[i] << " ";
            }
            inorder(in_node->child[node->num_keys]);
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
        if (node == nullptr) return;
        for (int i = 0; i < depth; i++) cout << "  ";
        cout << "[";
        for (int i = 0; i < node->num_keys; i++)
        {
            cout << node->key[i];
            if (i < node->num_keys - 1) cout << ", ";
        }
        cout << "]\n";
        if (!node->is_leaf)
        {
            InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(node);
            for (int i = 0; i <= node->num_keys; i++)
                DFS(in_node->child[i], depth + 1);
        }
    }
    void PrintNode(Node<Type, Ord> *node, int depth = 0)
    {
        if (node == nullptr) return;
        for (int i = 0; i < depth; i++) cout << "  ";
        for (int i = 0; i < node->num_keys; i++)
        {
            cout << node->key[i];
            if (i < node->num_keys - 1) cout << ",";
        }
        cout << "\n";
        if (!node->is_leaf)
        {
            InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(node);
            for (int i = 0; i <= node->num_keys; i++)
                PrintNode(in_node->child[i], depth + 1);
        }
    }
    void Print() { PrintNode(root); }
    void insertNonFull(Node<Type, Ord> *node, Type key)
    {
        if (node->is_leaf)
        {
            int i = node->num_keys - 1;
            while (i >= 0)
            {
                if (node->key[i] <= key) break;
                node->key[i + 1] = node->key[i];
                i--;
            }
            node->key[i + 1] = key;
            node->num_keys++;
            return;
        }
        int i = 0;
        while (i < node->num_keys)
        {
            if (key <= node->key[i]) break;
            i++;
        }
        InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(node);
        insertNonFull(in_node->child[i], key);
        if (in_node->child[i]->num_keys == Ord)
            splitChild(node, i, in_node->child[i]);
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
            temp_node->key[i] = child_node->key[i + mid + 1];
        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *new_node = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *sibling_node = static_cast<InternalNode<Type, Ord> *>(temp_node);
            for (int i = 0; i <= temp_node->num_keys; i++)
                sibling_node->child[i] = new_node->child[i + mid + 1];
        }
        child_node->num_keys = mid;
        InternalNode<Type, Ord> *parent_node = static_cast<InternalNode<Type, Ord> *>(node);
        for (int i = parent_node->num_keys; i >= index + 1; i--)
            parent_node->child[i + 1] = parent_node->child[i];
        parent_node->child[index + 1] = temp_node;
        for (int i = parent_node->num_keys - 1; i >= index; i--)
            parent_node->key[i + 1] = parent_node->key[i];
        parent_node->key[index] = child_node->key[mid];
        parent_node->num_keys++;
    }
    void insert(Type key)
    {
        if (root == nullptr)
        {
            LeafNode<Type, Ord> *leaf = new LeafNode<Type, Ord>();
            leaf->is_leaf = true;
            leaf->num_keys = 1;
            leaf->key[0] = key;
            root = leaf;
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
    int minimumKeys() { return (Ord - 1) / 2; }
    Type getPredecessor(Node<Type, Ord> *node, int index)
    {
        Node<Type, Ord> *curr = childAt(node, index);
        while (!curr->is_leaf)
            curr = childAt(curr, curr->num_keys);
        return curr->key[curr->num_keys - 1];
    }
    Type getSuccessor(Node<Type, Ord> *node, int index)
    {
        Node<Type, Ord> *curr = childAt(node, index + 1);
        while (!curr->is_leaf)
            curr = childAt(curr, 0);
        return curr->key[0];
    }
    void fixChild(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        if (child_node->num_keys >= minimumKeys()) return;
        bool can_prev = false;
        if (idx > 0)
        {
            if (node->child[idx - 1]->num_keys > minimumKeys())
                can_prev = true;
        }
        bool can_next = false;
        if (idx < node->num_keys)
        {
            if (node->child[idx + 1]->num_keys > minimumKeys())
                can_next = true;
        }
        if (can_prev) borrowFromPrev(node, idx);
        else if (can_next) borrowFromNext(node, idx);
        else if (idx > 0) merge(node, idx - 1);
        else merge(node, idx);
    }
    void deleteFromNode(Node<Type, Ord> *n, Type key)
    {
        if (n == nullptr) return;
        int i = 0;
        while (i < n->num_keys)
        {
            if (key <= n->key[i]) break;
            i++;
        }
        if (n->is_leaf)
        {
            if (i < n->num_keys)
            {
                if (n->key[i] == key)
                {
                    for (int j = i; j < n->num_keys - 1; j++)
                        n->key[j] = n->key[j + 1];
                    n->num_keys--;
                }
            }
            return;
        }
        InternalNode<Type, Ord> *in_node = static_cast<InternalNode<Type, Ord> *>(n);
        bool found = false;
        if (i < n->num_keys)
        {
            if (n->key[i] == key) found = true;
        }
        if (found)
        {
            Type pred = getPredecessor(n, i);
            n->key[i] = pred;
            deleteFromNode(in_node->child[i], pred);
            fixChild(in_node, i);
        }
        else
        {
            deleteFromNode(in_node->child[i], key);
            fixChild(in_node, i);
        }
    }
    void borrowFromPrev(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        Node<Type, Ord> *sib_node = node->child[idx - 1];
        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *in_child = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *in_sib = static_cast<InternalNode<Type, Ord> *>(sib_node);
            for (int i = child_node->num_keys; i >= 0; i--)
                in_child->child[i + 1] = in_child->child[i];
            in_child->child[0] = in_sib->child[sib_node->num_keys];
        }
        for (int i = child_node->num_keys - 1; i >= 0; i--)
            child_node->key[i + 1] = child_node->key[i];
        child_node->key[0] = node->key[idx - 1];
        node->key[idx - 1] = sib_node->key[sib_node->num_keys - 1];
        child_node->num_keys++;
        sib_node->num_keys--;
    }
    void borrowFromNext(InternalNode<Type, Ord> *node, int idx)
    {
        Node<Type, Ord> *child_node = node->child[idx];
        Node<Type, Ord> *sib_node = node->child[idx + 1];
        child_node->key[child_node->num_keys] = node->key[idx];
        if (!child_node->is_leaf)
        {
            InternalNode<Type, Ord> *in_child = static_cast<InternalNode<Type, Ord> *>(child_node);
            InternalNode<Type, Ord> *in_sib = static_cast<InternalNode<Type, Ord> *>(sib_node);
            in_child->child[child_node->num_keys + 1] = in_sib->child[0];
        }
        node->key[idx] = sib_node->key[0];
        for (int i = 0; i < sib_node->num_keys - 1; i++)
            sib_node->key[i] = sib_node->key[i + 1];
        if (!sib_node->is_leaf)
        {
            InternalNode<Type, Ord> *in_sib = static_cast<InternalNode<Type, Ord> *>(sib_node);
            for (int i = 0; i < sib_node->num_keys; i++)
                in_sib->child[i] = in_sib->child[i + 1];
        }
        child_node->num_keys++;
        sib_node->num_keys--;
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
            InternalNode<Type, Ord> *in_left = static_cast<InternalNode<Type, Ord> *>(left_node);
            InternalNode<Type, Ord> *in_right = static_cast<InternalNode<Type, Ord> *>(right_node);
            for (int i = 0; i <= right_node->num_keys; i++)
                in_left->child[left_count + i] = in_right->child[i];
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
        if (root == nullptr) return;
        if (root->num_keys != 0) return;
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
        if (root == nullptr) return;
        if (root->is_leaf) deleteFromNode(root, key);
        else
        {
            Delete(static_cast<InternalNode<Type, Ord> *>(root), key);
        }
        shrinkRoot();
    }
    void Delete(InternalNode<Type, Ord> *node, Type key)
    {
        if (node == nullptr) return;
        deleteFromNode(node, key);
        if (node == root) shrinkRoot();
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
    t1.DisplayInorder();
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
    t.DisplayInorder();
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
    t2.DisplayInorder();
    return 0;
}
