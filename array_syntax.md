# C++ syntax (KISS) với Array (Vector & Mảng tĩnh)

## 1) Khai báo (Declaration)

### Vector (Mảng động - Khuyên dùng)
Linh hoạt, tự quản lý bộ nhớ, có nhiều hàm hỗ trợ.
```cpp
#include <vector>
using namespace std;

vector<int> a;             // Khai báo rỗng
vector<int> b(10);         // 10 phần tử, mặc định = 0
vector<int> c(10, 5);      // 10 phần tử, tất cả = 5
vector<int> d = {1, 2, 3}; // Khởi tạo trực tiếp
```

### Mảng tĩnh (Static Array)
Kích thước cố định, nhanh hơn một chút, thường dùng khi biết trước giới hạn (ví dụ `n <= 10^6`).
```cpp
int a[1005];            // Khai báo mảng a có 1005 phần tử (giá trị rác nếu trong main)
int b[10] = {0};        // Khai báo và gán tất cả = 0
```
*Lưu ý:* Nếu khai báo mảng lớn (> 10^6 phần tử), nên để ra ngoài `main` (biến toàn cục) để tránh tràn stack.

## 2) Truy cập & Nhập xuất

### Truy cập
```cpp
a[0] = 10;      // Gán giá trị
int x = a[i];   // Lấy giá trị tại chỉ số i
```

### Nhập mảng (Pattern quen thuộc)
```cpp
int n; 
cin >> n;
vector<int> a(n);
for(int i = 0; i < n; i++) cin >> a[i];
```

### Xuất mảng
```cpp
for(int i = 0; i < n; i++) cout << a[i] << " ";
cout << '\n';
```

## 3) Các thao tác thường dùng với Vector

### Thêm/Xóa phần tử cuối
```cpp
vector<int> v;
v.push_back(10); // Thêm 10 vào cuối. v = {10}
v.pop_back();    // Xóa phần tử cuối. v = {}
```

### Kích thước
```cpp
int sz = v.size(); // Trả về số lượng phần tử (kiểu size_t hoặc int)
```

### Sắp xếp (Sort) - Cần `#include <algorithm>`
```cpp
sort(v.begin(), v.end());                 // Tăng dần
sort(v.begin(), v.end(), greater<int>()); // Giảm dần
```

### Đảo ngược (Reverse)
```cpp
reverse(v.begin(), v.end());
```

### Lấy đầu/cuối
```cpp
int first = v.front(); // Phần tử đầu tiên (a[0])
int last = v.back();   // Phần tử cuối cùng (a[n-1])
```

## 4) Duyệt mảng (Looping)

### Duyệt theo chỉ số (Index)
Dùng khi cần biết vị trí `i`.
```cpp
for (int i = 0; i < v.size(); i++) {
    // thao tác với v[i]
}
```

### Duyệt theo giá trị (Range-based for - C++11)
Gọn hơn, dùng khi chỉ cần giá trị.
```cpp
for (int x : v) {
    cout << x << " ";

}

// Nếu muốn thay đổi giá trị trong mảng:
for (int &x : v) {
    x *= 2; // Nhân đôi mọi phần tử
}
```

## 5) Mảng 2 chiều (Ma trận)

### Vector 2 chiều
```cpp
int n, m;
cin >> n >> m;
// Tạo ma trận n hàng, m cột
vector<vector<int>> mt(n, vector<int>(m)); 

for(int i = 0; i < n; i++) {
    for(int j = 0; j < m; j++) {
        cin >> mt[i][j];
    }
}
```

### Mảng 2 chiều tĩnh
```cpp
int mt[100][100]; // Tối đa 100x100
```

## 6) Slicing (tương tự Python)

Python has convenient slicing syntax (e.g. a[l:r]). C++ has no built-in slice operator, but you can achieve the same results in several idiomatic ways.

- Copy a subrange into a new vector (r is exclusive, like Python):
```cpp
// copy slice [l, r)
int l = 2, r = 5;
vector<int> v = {0,1,2,3,4,5,6};
vector<int> tmpLeft(v.begin() + l, v.begin() + r); // {2,3,4}
```

- Create a non-owning view (no copy) with std::span (C++20):
```cpp
#include <span>

// view into a vector
std::span<int> view(v.data() + l, r - l); // references elements [l, r)

// view into a static array
int a[] = {0,1,2,3,4,5};
std::span<int> s(a + l, r - l);
```

- Helper function for convenience:
```cpp
template<typename T>
std::vector<T> slice(const std::vector<T>& v, size_t l, size_t r) {
    if (l >= v.size() || l >= r) return {};
    r = std::min(r, v.size());
    return std::vector<T>(v.begin() + l, v.begin() + r);
}

// usage:
auto sub2 = slice(v, 2, 5); // {2,3,4}
```

Notes:
- Indices are zero-based; r is exclusive to match Python semantics.
- Negative indices and step slicing (e.g. a[::-1]) are not supported natively — implement manually if needed.
- std::span requires C++20 and provides a view (no copy). The iterator-constructor creates a new vector (copy).
