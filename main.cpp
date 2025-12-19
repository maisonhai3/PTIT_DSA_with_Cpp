#include <bits/stdc++.h>
using namespace std;

void merge(vector<int>& A, int left, int pivot, int right) {
    // Copy to 2 temp vectors: [left, pivot) and [pivot, right)
    const int n1 = pivot - left;
    const int n2 = right - pivot;
    vector<int> leftSide(n1);
    vector<int> rightSide(n2);

    for (int i = 0; i < n1; i++)
        leftSide[i] = A[left + i];
    for (int j = 0; j < n2; j++)
        rightSide[j] = A[pivot + j];

    // Merge to A with in-place
    int i = 0;
    int j = 0;
    int k = left;
    while (i < n1 && j < n2)
    {
        if (leftSide[i] <= rightSide[j])
        {
            A[k] = leftSide[i];
            i++;
        }
        else
        {
            A[k] = rightSide[j];
            j++;
        }
        k ++;
    }

    // Copy the rest, Left first, Right second
    while (i < n1)
    {
        A[k] = leftSide[i];
        i++;
        k++;
    }

    // Done
    while (j < n2)
    {
        A[k] = rightSide[j];
        j++;
        k++;
    }
}

void mergeSort(vector<int>& A, int left, int right) {
    // Base case
    if (right - left <= 1)
        return;

    // Calculate pointers
    const int mid = left + (right - left) / 2;

    // Recursive - the imagination
    mergeSort(A, left, mid);
    mergeSort(A, mid, right);

    // Merge - the magic
    merge(A, left, mid, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        // Main logic
        mergeSort(a, 0, n);

        // Print out
        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << '\n';
    }

    return 0;
}