#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/*
Team Members:
1. Mohamed Ahmed Arafat (ID: 20242266)
2. Mohamed AlSayed AbdAlHamed (ID: 20242268)
3. Mohammed Tamer Salah (ID: 20242272)
4. Youssef Ismail Mohamed (ID: 20240680)
5. zyad Ahmed Abo-Elyazid (ID: 20240208)
*/

/*
 * Suffix Array construction in O(n log^2 n) using prefix doubling.
 *
 * Data per suffix:
 *   id - original suffix index (starting position)
 *   r1 - rank of the first key  (current rank)
 *   r2 - rank of the second key (tag) = rank of id + k, or -1 if out of range
 *
 * Each iteration (for k = 1, 2, 4, ...):
 *   1) Merge sort based on id, then linear scan to set r2.
 *   2) One merge sort for tags (by r1, r2), then linear scan to set new r1.
 *   3) Print the inverse of the suffix array (rank array by id).
 *
 * Finally print the suffix array.
 */

struct Suffix
{
    int id;
    int r1;
    int r2;
};

bool cmpById(const Suffix &a, const Suffix &b)
{
    return a.id < b.id;
}

bool cmpByTags(const Suffix &a, const Suffix &b)
{
    if (a.r1 != b.r1)
        return a.r1 < b.r1;
    return a.r2 < b.r2;
}

void mergeById(vector<Suffix> &arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Suffix> L(n1), R(n2);
    for (int i = 0; i < n1; ++i)
    {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; ++j)
    {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (cmpById(L[i], R[j]) || (!cmpById(R[j], L[i]) /* L[i].id == R[j].id */))
        {
            // stable: take left when equal
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }
    while (i < n1)
    {
        arr[k++] = L[i++];
    }
    while (j < n2)
    {
        arr[k++] = R[j++];
    }
}

void mergeSortById(vector<Suffix> &arr, int left, int right)
{
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortById(arr, left, mid);
    mergeSortById(arr, mid + 1, right);
    mergeById(arr, left, mid, right);
}

void mergeByTags(vector<Suffix> &arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Suffix> L(n1), R(n2);
    for (int i = 0; i < n1; ++i)
    {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; ++j)
    {
        R[j] = arr[mid + 1 + j];
    }
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        // Compare by (r1, r2). Stable merge: prefer left on tie.
        bool rightLess = cmpByTags(R[j], L[i]);
        if (!rightLess)
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }
    while (i < n1)
    {
        arr[k++] = L[i++];
    }
    while (j < n2)
    {
        arr[k++] = R[j++];
    }
}

void mergeSortByTags(vector<Suffix> &arr, int left, int right)
{
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortByTags(arr, left, mid);
    mergeSortByTags(arr, mid + 1, right);
    mergeByTags(arr, left, mid, right);
}

void printInverse(const vector<Suffix> &arr, int n, const string &label)
{
    // Inverse suffix array (rank array): rank[id] = position/rank of suffix starting at id.
    vector<int> inv(n, 0);
    for (int i = 0; i < n; ++i)
    {
        inv[arr[i].id] = arr[i].r1;
    }
    cout << label;
    for (int i = 0; i < n; ++i)
    {
        cout << inv[i];
        if (i + 1 < n) cout << ' ';
    }
    cout << '\n';
}

void printSuffixArray(const vector<Suffix> &arr, int n)
{
    // arr is sorted by (r1, r2) so the order of ids is the suffix array.
    cout << "Suffix Array: ";
    for (int i = 0; i < n; ++i)
    {
        cout << arr[i].id;
        if (i + 1 < n)
            cout << ' ';
    }
    cout << '\n';
}

vector<int> buildSuffixArray(const string &s)
{
    int n = (int)s.size();
    vector<Suffix> arr(n);
    // Initial step: set r1 based on the first character, r2 unknown.
    for (int i = 0; i < n; ++i)
    {
        arr[i].id = i;
        arr[i].r1 = (unsigned char)s[i];
        arr[i].r2 = -1;
    }
    // Sort by initial tag (first character) using merge sort, then set r1 by linear scan.
    mergeSortByTags(arr, 0, n - 1);
    // Linear scan to assign compressed ranks (r1).
    vector<int> newR1(n, 0);
    newR1[0] = 0;
    for (int i = 1; i < n; ++i)
    {
        if (arr[i].r1 == arr[i - 1].r1 && arr[i].r2 == arr[i - 1].r2)
        {
            newR1[i] = newR1[i - 1];
        }
        else
        {
            newR1[i] = newR1[i - 1] + 1;
        }
    }
    for (int i = 0; i < n; ++i)
    {
        arr[i].r1 = newR1[i];
    }
    cout << "Initial (k=0, sorted by first character):\n";
    printInverse(arr, n, "Inverse SA: ");
    // Prefix doubling: k = 1, 2, 4, ...
    for (int k = 1; k < n; k *= 2)
    {
        // 1) Merge sort based on id then linear scan for set r2.
        mergeSortById(arr, 0, n - 1);
        // After sorting by id, arr[i].id == i (a permutation of 0..n-1 in id order),
        // so we can read the rank of (id + k) directly.
        for (int i = 0; i < n; ++i)
        {
            int nextId = arr[i].id + k;
            if (nextId < n)
            {
                // arr is sorted by id, so index nextId holds the suffix with id == nextId.
                arr[i].r2 = arr[nextId].r1;
            }
            else
            {
                arr[i].r2 = -1;
            }
        }
        // 2) One merge sort for tags (r1, r2) then set new r1, linear scan for set r1.
        mergeSortByTags(arr, 0, n - 1);
        newR1.assign(n, 0);
        newR1[0] = 0;
        for (int i = 1; i < n; ++i)
        {
            if (arr[i].r1 == arr[i - 1].r1 && arr[i].r2 == arr[i - 1].r2)
            {
                newR1[i] = newR1[i - 1];
            }
            else
            {
                newR1[i] = newR1[i - 1] + 1;
            }
        }
        for (int i = 0; i < n; ++i)
        {
            arr[i].r1 = newR1[i];
        }
        // 3) Print the inverse of the suffix array (intermediate step).
        cout << "After k=" << k << ":\n";
        printInverse(arr, n, "Inverse SA: ");
        // Optimization: if all ranks are unique, we are done.
        if (arr[n - 1].r1 == n - 1)
        {
            break;
        }
    }
    printSuffixArray(arr, n);
    vector<int> sa(n);
    for (int i = 0; i < n; ++i)
    {
        sa[i] = arr[i].id;
    }
    return sa;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    if (!(cin >> s))
        return 0;

    // Build suffix array and print intermediate steps.
    buildSuffixArray(s);

    return 0;
}
