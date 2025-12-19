# C++ syntax (KISS) để làm bài sắp xếp bằng Merge Sort

## 1) Khung chương trình + I/O nhanh
```cpp
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;                 // số test

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        // TODO: merge sort a

        for (int i = 0; i < n; i++) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << '\n';
    }
}
```

## 2) Hàm Merge Sort (đệ quy) + mảng phụ dùng chung
- Ý chính: tạo `tmp` 1 lần có cùng kích thước `a`, rồi truyền vào hàm để tránh cấp phát nhiều lần.

### Prototype (khai báo hàm)
```cpp
static void mergeSort(vector<int>& a, vector<int>& tmp, int l, int r);
```

### Merge Sort code
```cpp
static void mergeSort(vector<int>& a, vector<int>& tmp, int l, int r) {
    if (r - l <= 1) return;              // đoạn [l, r) có 0 hoặc 1 phần tử

    int m = l + (r - l) / 2;
    mergeSort(a, tmp, l, m);
    mergeSort(a, tmp, m, r);

    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else              tmp[k++] = a[j++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];

    for (int t = l; t < r; t++) a[t] = tmp[t];
}
```

### Cách gọi trong `main`
```cpp
vector<int> tmp(n);
mergeSort(a, tmp, 0, n);
```

## 3) Các cú pháp bạn sẽ dùng nhiều

### Vòng lặp đọc / in
```cpp
for (int i = 0; i < n; i++) cin >> a[i];
for (int i = 0; i < n; i++) {
    if (i) cout << ' ';
    cout << a[i];
}
cout << '\n';
```

### Vector cơ bản
```cpp
vector<int> a;        // mảng động
vector<int> a(n);     // n phần tử
int x = a[i];         // truy cập phần tử
```

### Hàm (function) cơ bản
```cpp
int add(int x, int y) { return x + y; }

// void: không trả về
void f() { /* ... */ }
```

## 4) Gợi ý nhỏ (đúng đề n tới 1e6)
- `ios::sync_with_stdio(false); cin.tie(nullptr);` là bắt buộc để đọc nhanh.
- `vector<int> a(n), tmp(n);` ~ 8MB cho 1e6 phần tử (OK).

