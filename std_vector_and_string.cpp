#include <assert.h>
#include <cstring>
#include <iostream>

class C { // Needed for testing
private:
  int value;

public:
  C(int v = 0) : value(v) {}
  C(const C &other) : value(other.value) {}
  C(C &&other) noexcept : value(other.value) { other.value = 0; }
  C &operator=(const C &other) {
    if (this != &other) {
      value = other.value;
    }
    return *this;
  }
  C &operator=(C &&other) noexcept {
    if (this != &other) {
      value = other.value;
      other.value = 0;
    }
    return *this;
  }
  ~C() {}
  int get_val() { return value; }
};

///----------- DO NOT MODIFY ABOVE THIS LINE -----------///

// Please declare functions inside class and define them outside

template <class T>
class Vector {
private:
  T *start = nullptr;
  size_t alloc_len = 0;
  size_t real_len = 0;

  void resize(size_t new_size);

public:
  Vector();                       // Default constructor
  Vector(size_t n, const T &val); // Fill constructor
  Vector(const Vector<T> &);     // Copy constructor
  Vector(Vector<T> &&) noexcept; // Move constructor
  Vector<T> &operator=(const Vector<T> &); // Copy assignment
  Vector<T> &operator=(Vector<T> &&) noexcept; // Move assignment
  ~Vector();                     // Destructor

  void push_back_copy(const T &val);
  void push_back_move(T &&val);
  void pop_back();
  size_t length() const;

  T &operator[](size_t index);
  const T &operator[](size_t index) const;
  bool operator==(const Vector<T> &other) const;
};

typedef Vector<char> String;

template <>
class Vector<char> {
private:
  char *start = nullptr;
  size_t alloc_len = 0;
  size_t real_len = 0;

  void resize(size_t new_size);

public:
  Vector();                        // Empty string
  Vector(size_t n, char c);        // n copies of char
  Vector(const char *s);           // From C-string
  Vector(const Vector<char> &);
  Vector(Vector<char> &&) noexcept;
  Vector<char> &operator=(const Vector<char> &);
  Vector<char> &operator=(Vector<char> &&) noexcept;
  Vector<char> &operator=(const char *s);
  ~Vector();

  void push_back_copy(char c);
  void pop_back();

  size_t length() const;
  char &operator[](size_t i);
  const char &operator[](size_t i) const;
  bool operator==(const Vector<char> &other) const;

  Vector<char> &operator+=(char c);
  Vector<char> &operator+=(const char *s);
  Vector<char> &operator+=(const Vector<char> &s);
  friend Vector<char> operator+(const Vector<char> &a, const Vector<char> &b);
  friend std::ostream &operator<<(std::ostream &os, const Vector<char> &s);
};

// Use partial template specialization
// Define all member functions here
template <class T>
Vector<T>::Vector() : start(nullptr), alloc_len(0), real_len(0) {}

template <class T>
Vector<T>::Vector(size_t n, const T &val) {
  alloc_len = real_len = n;
  start = new T[alloc_len];
  for (size_t i = 0; i < n; ++i) start[i] = val;
}

template <class T>
Vector<T>::Vector(const Vector<T> &other)
  : alloc_len(other.alloc_len), real_len(other.real_len) {
  start = new T[alloc_len];
  for (size_t i = 0; i < real_len; ++i) start[i] = other.start[i];
}

template <class T>
Vector<T>::Vector(Vector<T> &&other) noexcept
  : start(other.start), alloc_len(other.alloc_len), real_len(other.real_len) {
  other.start = nullptr;
  other.alloc_len = other.real_len = 0;
}

template <class T>
Vector<T> &Vector<T>::operator=(const Vector<T> &other) {
  if (this != &other) {
    delete[] start;
    alloc_len = other.alloc_len;
    real_len = other.real_len;
    start = new T[alloc_len];
    for (size_t i = 0; i < real_len; ++i) start[i] = other.start[i];
  }
  return *this;
}

template <class T>
Vector<T> &Vector<T>::operator=(Vector<T> &&other) noexcept {
  if (this != &other) {
    delete[] start;
    start = other.start;
    alloc_len = other.alloc_len;
    real_len = other.real_len;
    other.start = nullptr;
    other.alloc_len = other.real_len = 0;
  }
  return *this;
}

template <class T>
Vector<T>::~Vector() {
  delete[] start;
}

template <class T>
void Vector<T>::resize(size_t new_size) {
  T *new_start = new T[new_size];
  for (size_t i = 0; i < real_len; ++i)
    new_start[i] = std::move(start[i]);
  delete[] start;
  start = new_start;
  alloc_len = new_size;
}

template <class T>
void Vector<T>::push_back_copy(const T &val) {
  if (real_len == alloc_len) resize(alloc_len ? alloc_len * 2 : 1);
  start[real_len++] = val;
}

template <class T>
void Vector<T>::push_back_move(T &&val) {
  if (real_len == alloc_len) resize(alloc_len ? alloc_len * 2 : 1);
  start[real_len++] = std::move(val);
}

template <class T>
void Vector<T>::pop_back() {
  if (real_len > 0) real_len--;
}

template <class T>
size_t Vector<T>::length() const {
  return real_len;
}

template <class T>
T &Vector<T>::operator[](size_t index) {
  return start[index];
}

template <class T>
const T &Vector<T>::operator[](size_t index) const {
  return start[index];
}

template <class T>
bool Vector<T>::operator==(const Vector<T> &other) const {
  if (real_len != other.real_len) return false;
  for (size_t i = 0; i < real_len; ++i)
    if (!(start[i] == other.start[i])) return false;
  return true;
}

// Helper to compute length of C-string
static size_t cstrlen(const char *s) {
  size_t len = 0;
  while (s[len]) ++len;
  return len;
}

void Vector<char>::resize(size_t new_size) {
  char *new_start = new char[new_size];
  for (size_t i = 0; i < real_len; ++i)
    new_start[i] = std::move(start[i]);
  delete[] start;
  start = new_start;
  alloc_len = new_size;
}

Vector<char>::Vector() : start(nullptr), alloc_len(0), real_len(0) {}

Vector<char>::Vector(size_t n, char c) {
  alloc_len = real_len = n;
  start = new char[alloc_len];
  for (size_t i = 0; i < n; ++i) start[i] = c;
}

Vector<char>::Vector(const char *s) {
  real_len = cstrlen(s);
  alloc_len = real_len;
  start = new char[alloc_len];
  for (size_t i = 0; i < real_len; ++i) start[i] = s[i];
}

Vector<char>::Vector(const Vector<char> &other)
  : alloc_len(other.alloc_len), real_len(other.real_len) {
  start = new char[alloc_len];
  for (size_t i = 0; i < real_len; ++i) start[i] = other.start[i];
}

Vector<char>::Vector(Vector<char> &&other) noexcept
  : start(other.start), alloc_len(other.alloc_len), real_len(other.real_len) {
  other.start = nullptr;
  other.alloc_len = other.real_len = 0;
}

Vector<char> &Vector<char>::operator=(const Vector<char> &other) {
  if (this != &other) {
    delete[] start;
    alloc_len = other.alloc_len;
    real_len = other.real_len;
    start = new char[alloc_len];
    for (size_t i = 0; i < real_len; ++i) start[i] = other.start[i];
  }
  return *this;
}

Vector<char> &Vector<char>::operator=(Vector<char> &&other) noexcept {
  if (this != &other) {
    delete[] start;
    start = other.start;
    alloc_len = other.alloc_len;
    real_len = other.real_len;
    other.start = nullptr;
    other.alloc_len = other.real_len = 0;
  }
  return *this;
}

Vector<char> &Vector<char>::operator=(const char *s) {
  delete[] start;
  real_len = cstrlen(s);
  alloc_len = real_len;
  start = new char[alloc_len];
  for (size_t i = 0; i < real_len; ++i) start[i] = s[i];
  return *this;
}

Vector<char>::~Vector() {
  delete[] start;
}

void Vector<char>::push_back_copy(char c) {
  if (real_len == alloc_len) resize(alloc_len ? alloc_len * 2 : 1);
  start[real_len++] = c;
}

void Vector<char>::pop_back() {
  if (real_len > 0) real_len--;
}

size_t Vector<char>::length() const {
  return real_len;
}

char &Vector<char>::operator[](size_t i) {
  return start[i];
}

const char &Vector<char>::operator[](size_t i) const {
  return start[i];
}

bool Vector<char>::operator==(const Vector<char> &other) const {
  if (real_len != other.real_len) return false;
  for (size_t i = 0; i < real_len; ++i)
    if (start[i] != other.start[i]) return false;
  return true;
}

Vector<char> &Vector<char>::operator+=(char c) {
  push_back_copy(c);
  return *this;
}

Vector<char> &Vector<char>::operator+=(const char *s) {
  size_t len = cstrlen(s);
  if (real_len + len > alloc_len) resize(std::max(alloc_len * 2, real_len + len));
  for (size_t i = 0; i < len; ++i)
    start[real_len++] = s[i];
  return *this;
}

Vector<char> &Vector<char>::operator+=(const Vector<char> &s) {
  if (real_len + s.real_len > alloc_len) resize(std::max(alloc_len * 2, real_len + s.real_len));
  for (size_t i = 0; i < s.real_len; ++i)
    start[real_len++] = s.start[i];
  return *this;
}

Vector<char> operator+(const Vector<char> &a, const Vector<char> &b) {
  Vector<char> result;
  result.resize(a.real_len + b.real_len);
  for (size_t i = 0; i < a.real_len; ++i)
    result.push_back_copy(a.start[i]);
  for (size_t i = 0; i < b.real_len; ++i)
    result.push_back_copy(b.start[i]);
  return result;
}

std::ostream &operator<<(std::ostream &os, const Vector<char> &s) {
  for (size_t i = 0; i < s.length(); ++i)
    os << s[i];
  return os;
}


///----------- DEFINE TO SWITCH ON THE QUERY -----------///

// For switching on testing of a query, just do the following
// #define QUERY_<number of query> . For example, #define QUERY_22
// Uncomment below to switch queries ON

// #define QUERY_1
// #define QUERY_2
// #define QUERY_3
// and so on....

///----------- DO NOT MODIFY BELOW THIS LINE -----------///

int main() {

  Vector<Vector<int>> vect; // Empty vector of vectors
  Vector<String> sr_vect;   // Empty vector of strings
  Vector<C> obj_vect;       // Empty vector of objects of class C

  int num_of_queries;
  std::cin >> num_of_queries;
  while (num_of_queries--) {
    char type[50];
    char query[50];
    std::cin >> type >> query;
    if (strcmp(type, "Vector") == 0) {
      if (strcmp(query, "output") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_1
        for (int i = 0; i < vect[x].length(); i++) {
          std::cout << vect[x][i] << ' ';
        }
        std::cout << std::endl;
#endif
      } else if (strcmp(query, "create_empty") == 0) {
#ifdef QUERY_2
        Vector<int> v;
        vect.push_back_copy(v);
#endif
      } else if (strcmp(query, "create_value") == 0) {
        int n, k;
        std::cin >> n >> k;
#ifdef QUERY_3
        Vector<int> v(n, k);
        vect.push_back_copy(v);
#endif
      } else if (strcmp(query, "push") == 0) {
        int x, k;
        std::cin >> x >> k;
#ifdef QUERY_4
        vect[x].push_back_copy(k);
#endif
      } else if (strcmp(query, "pop") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_5
        vect[x].pop_back();
#endif
      } else if (strcmp(query, "assign_copy") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_6
        vect[x] = vect[y];
#endif
      } else if (strcmp(query, "assign_move") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_7
        vect[x] = std::move(vect[y]);
#endif
      } else if (strcmp(query, "equal") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_8
        std::cout << (vect[x] == vect[y] ? "YES" : "NO") << std::endl;
#endif
      } else if (strcmp(query, "modify") == 0) {
        int x, i, k;
        std::cin >> x >> i >> k;
#ifdef QUERY_9
        vect[x][i] = k;
#endif
      } else if (strcmp(query, "element") == 0) {
        int x, i;
        std::cin >> x >> i;
#ifdef QUERY_10
        std::cout << vect[x][i] << std::endl;
#endif
      } else {
        std::cout << "Oh no! Should not reach here!!" << std::endl;
        std::cout
            << "Either you modified the code or your input queries are wrong"
            << std::endl;
        assert(0);
      }
    } else if (strcmp(type, "String") == 0) {
      if (strcmp(query, "output") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_11
        std::cout << sr_vect[x] << std::endl;
#endif
      } else if (strcmp(query, "create_empty") == 0) {
#ifdef QUERY_12
        String s;
        sr_vect.push_back_copy(s);
#endif
      } else if (strcmp(query, "create_value") == 0) {
        int n;
        char c;
        std::cin >> n >> c;
#ifdef QUERY_13
        String s(n, c);
        sr_vect.push_back_copy(s);
#endif
      } else if (strcmp(query, "create_special") == 0) {
#ifdef QUERY_14
        String s("Hello World!");
        sr_vect.push_back_copy(s);
#endif
      } else if (strcmp(query, "push") == 0) {
        int x;
        char c;
        std::cin >> x >> c;
#ifdef QUERY_15
        sr_vect[x].push_back_copy(c);
#endif
      } else if (strcmp(query, "pop") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_16
        sr_vect[x].pop_back();
#endif
      } else if (strcmp(query, "assign_copy") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_17
        sr_vect[x] = sr_vect[y];
#endif
      } else if (strcmp(query, "assign_move") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_18
        sr_vect[x] = std::move(sr_vect[y]);
#endif
      } else if (strcmp(query, "assign_special") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_19
        sr_vect[x] = "Hello World!";
#endif
      } else if (strcmp(query, "equal") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_20
        std::cout << (sr_vect[x] == sr_vect[y] ? "YES" : "NO") << std::endl;
#endif
      } else if (strcmp(query, "modify") == 0) {
        int x, i;
        char c;
        std::cin >> x >> i >> c;
#ifdef QUERY_21
        sr_vect[x][i] = c;
#endif
      } else if (strcmp(query, "element") == 0) {
        int x, i;
        std::cin >> x >> i;
#ifdef QUERY_22
        std::cout << sr_vect[x][i] << std::endl;
#endif
      } else if (strcmp(query, "append_character") == 0) {
        int x;
        char c;
        std::cin >> x >> c;
#ifdef QUERY_23
        sr_vect[x] += c;
#endif
      } else if (strcmp(query, "append_string") == 0) {
        int x, y;
        std::cin >> x >> y;
#ifdef QUERY_24
        sr_vect[x] += sr_vect[y];
#endif
      } else if (strcmp(query, "append_special") == 0) {
        int x;
        std::cin >> x;
#ifdef QUERY_25
        sr_vect[x] += "Hello World!";
#endif
      } else if (strcmp(query, "concatenate") == 0) {
        int x, y, z;
        std::cin >> x >> y >> z;
#ifdef QUERY_26
        sr_vect[x] = sr_vect[y] + sr_vect[z];
#endif
      } else {
        std::cout << "Oh no! Should not reach here!!" << std::endl;
        std::cout
            << "Either you modified the code or your input queries are wrong"
            << std::endl;
        assert(0);
      }
    } else if (strcmp(type, "Object") == 0) {
      if (strcmp(query, "move") == 0) {
        int x;
        std::cin >> x;
        C obj(x);
#ifdef QUERY_27
        obj_vect.push_back_move(std::move(obj));
        std::cout << obj.get_val() << std::endl;
#endif
      } else if (strcmp(query, "copy") == 0) {
        int x;
        std::cin >> x;
        C obj(x);
#ifdef QUERY_28
        obj_vect.push_back_copy(obj);
        std::cout << obj.get_val() << std::endl;
#endif
      } else {
        std::cout << "Oh no! Should not reach here!!" << std::endl;
        std::cout
            << "Either you modified the code or your input queries are wrong"
            << std::endl;
        assert(0);
      }
    } else {
      std::cout << "Oh no! Should not reach here!!" << std::endl;
      std::cout
          << "Either you modified the code or your input queries are wrong"
          << std::endl;
      assert(0);
    }
  }
}
