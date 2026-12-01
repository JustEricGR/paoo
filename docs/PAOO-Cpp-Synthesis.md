# PAOO C++ Synthesis — Test Prep

Dec 1, 2026 · @Eric

## The 15 traps most likely on Friday

Most trick questions come down to one of these: what gets copied (the object or just a pointer), which special function runs, and in what order things are built and destroyed.

1. `Buffer b2 = b1;` calls the **copy constructor**, not `operator=`. An `=` in a declaration is always construction.
2. `b2 = b1;` on an already existing `b2` calls **copy assignment** (`operator=`).
3. A reference must be initialized and can never be re-seated. `int& r = a; r = b;` copies the value of `b` into `a`; `r` still refers to `a`.
4. The compiler-generated copy constructor copies members one by one. For a raw pointer member that is a **shallow copy**: two objects share one heap block, so the second destructor frees it again (**double free**).
5. If a class owns a resource, write the destructor, copy constructor and copy assignment together (**Rule of Three**). Add the move constructor and move assignment and it becomes the **Rule of Five**.
6. Declaring any constructor removes the implicit **default constructor**. `Buffer b;` stops compiling once only `Buffer(int)` exists.
7. Declaring a copy constructor, copy assignment or destructor stops the compiler from generating the **move** operations; moves then fall back to copies.
8. Members are initialized in their **declaration order** in the class, not in the order written in the initializer list.
9. `const` members, reference members, and members with no default constructor **must** go in the initializer list.
10. `std::move` moves nothing by itself. It is only a cast to `T&&`; the move constructor or move assignment does the work.
11. A moved-from object is valid but unspecified. Our `Buffer` sets it to `m_data = nullptr, m_size = 0`, so its destructor runs `delete[] nullptr`, which is safe.
12. Passing or catching an object **by value** as its base class **slices** it. The derived part is cut off and virtual calls go to the base version.
13. Deleting a derived object through a base pointer without a **virtual destructor** is undefined behaviour (usually only the base destructor runs).
14. In a derived class's copy constructor or `operator=`, forgetting `Base(other)` or `Base::operator=(other)` leaves the base part default-built or unchanged (Item 12).
15. Objects are destroyed in **reverse order** of construction: locals last-in first-out, members in reverse declaration order, and the derived part before the base part.

## C++ syntax essentials

A declaration's meaning is read right to left from the name, and where `const` sits decides what is constant.

### Declarations at a glance

| Declaration | Meaning |
| --- | --- |
| `int x;` | local: garbage value (reading it is UB); global or static: 0 |
| `int x = 5;` / `int x(5);` / `int x{5};` | three ways to initialize; `{}` refuses narrowing (`int x{2.5};` is an error) |
| `int* p = &x;` | pointer to int; holds an address |
| `int& r = x;` | reference: another name for `x` |
| `const int* p` = `int const* p` | pointer to a **constant int**: `*p = 1` is an error, `p = &y` is fine |
| `int* const p = &x;` | **constant pointer** to int: `*p = 1` is fine, `p = &y` is an error |
| `const int* const p` | neither the pointer nor the value can change |
| `const int& r = 5;` | a const reference **can** bind a temporary (the temporary's life is extended) |
| `int& r = 5;` | **error**: a non-const lvalue reference cannot bind a temporary |
| `int&& rr = 5;` | rvalue reference: binds only to temporaries or `std::move(x)` |
| `auto a = x;` | type deduced; `auto` drops `&` and top-level `const`; write `auto&` to keep the reference |
| `int arr[5];` / `int* a = new int[5];` | stack array / heap array (free with `delete[] a`) |

### Stack, heap and static storage

- **Stack**: locals, destroyed automatically at the closing `}` of their block.
- **Heap**: anything made with `new`. It lives until you call `delete`. Pair `new` with `delete` and `new[]` with `delete[]`; mixing them is UB.
- **Static storage**: globals and `static` variables, created before `main` (or on first use for a local static) and destroyed after `main` ends.
- `delete p;` does **not** set `p` to `nullptr`. After it, `p` is a **dangling pointer**.
- `delete nullptr;` (or `delete[]` on null) is safe and does nothing.

### Three memory errors

| Error | What happens | Typical cause |
| --- | --- | --- |
| Memory leak | memory is never freed | `new` without `delete`; an exception skips the `delete` |
| Dangling pointer / reference | refers to an object whose lifetime ended | using a pointer after `delete`; returning a reference to a local |
| Double delete | the same block is freed twice: UB, often a crash | shallow copy of a pointer member |

### Header, source and build layout used in the course

- `.hpp` holds the class declaration; `.cpp` holds the member function definitions as `ReturnType Class::function(...) { }`.
- Defaults go only in the declaration: `Buffer(int size = 0);` in the header, not repeated in the `.cpp`.
- `#pragma once` or `#ifndef X / #define X / #endif` stops a header from being included twice.
- A member function defined inside the class body is implicitly `inline`.
- CMake: `project()`, `set(CMAKE_CXX_STANDARD 14)`, `include_directories(include)`, `add_executable(name src/main.cpp ...)`, and `target_link_libraries(name Threads::Threads)` for threads.

### Small syntax traps

- `Buffer b();` declares a **function** named `b` that returns a `Buffer` (the most vexing parse). It does not create an object. Write `Buffer b;` or `Buffer b{};`.
- `struct` and `class` differ only in the default access: `struct` is `public`, `class` is `private`. Inheritance defaults follow the same rule.
- A class definition ends with `};`. Forgetting the `;` is a compile error.
- `x = y = z = 15;` is parsed as `x = (y = (z = 15));`, right to left.

## References vs pointers

A reference is a permanent alias for one existing object. A pointer is a separate variable that holds an address and can change. Every test question about "how objects are linked" turns on that difference.

|  | Reference `T& r = x;` | Pointer `T* p = &x;` |
| --- | --- | --- |
| Must be initialized | **yes** (`int& r;` is an error) | no (but uninitialized is garbage) |
| Can be null | no | yes (`nullptr`) |
| Can be re-seated to another object | **never** | yes (`p = &y;`) |
| Access the object | `r` (used just like `x`) | `*p`, `p->member` |
| `sizeof` / `&` | gives the size or address **of `x`** | gives the pointer's own size or address |
| Is it an object of its own? | no, just a name | yes, it has its own memory |
| Arrays of them | not allowed | allowed |

### The re-seating trap

```cpp
int a = 1, b = 2;
int& r = a;   // r IS a from now on
r = b;        // copies the VALUE 2 into a; r still refers to a
r = 10;       // a == 10, b is still 2
&r == &a;     // true
```

### Pass by value, reference and pointer

```cpp
void byValue(Buffer b);        // copy constructor runs; changes stay local
void byRef(Buffer& b);         // no copy; changes affect the caller's object
void byConstRef(const Buffer& b); // no copy, read-only: the normal way to pass objects
void byPtr(Buffer* b);         // address passed; b can be nullptr; use b->print()
```

- Passing an object **by value** calls the copy constructor (or the move constructor if you pass a temporary or `std::move(x)`).
- That is why the copy constructor's parameter **must** be a reference: `Buffer(Buffer other)` would need a copy to make the copy, which is infinite recursion and is a compile error.
- `const T&` accepts lvalues **and** temporaries. `T&` accepts only non-const lvalues.

### Returning references

```cpp
int& bad() { int x = 5; return x; }         // DANGLING: x dies at }
int& ok(std::vector<int>& v) { return v[0]; } // fine: v outlives the call
Buffer& Buffer::operator=(const Buffer& o) { ...; return *this; } // fine: *this outlives the call
```

- Never return a reference or pointer to a **local** variable. The program compiles, then reads a dead object (UB).
- `*this` is the object itself; `this` is a pointer to it. `return *this;` returns the object; with return type `T&` no copy is made.

### Reference members

- A class with a member `std::string& m_name;` **must** set it in the constructor's initializer list.
- The compiler then **deletes** the implicit copy assignment, because a reference cannot be re-seated (Item 5). The copy constructor is still generated.
- Copying such an object makes both copies refer to the **same** outside object. That is aliasing, not a deep copy.

### lvalues, rvalues and `std::move`

- **lvalue**: has a name and an address (`x`, `*p`, `arr[2]`, a function returning `T&`).
- **rvalue**: a temporary with no name (`5`, `x + y`, `Buffer(3)`, a function returning by value).
- `T&&` binds to rvalues. `std::move(x)` is just a **cast** of `x` to `T&&`; the move constructor or move assignment does the actual moving.
- Trap: inside a function, a named parameter `Buffer&& b` is itself an **lvalue** (it has a name). To move it on, write `std::move(b)` again.
- Moving from a `const` object silently **copies**: `const Buffer a(3); Buffer b = std::move(a);` calls the copy constructor, because `const Buffer&&` cannot bind to `Buffer&&`.

## Classes and encapsulation

Encapsulation means the data is `private` and only the class's own functions can change it, so the object can never get into an invalid state from outside.

### The four OOP pillars and their C++ form

| Pillar | Idea | In C++ |
| --- | --- | --- |
| Encapsulation | hide data, expose behaviour | `private` members, `public` member functions, getters and setters |
| Abstraction | show only what matters | abstract classes and interfaces with pure virtual functions (`= 0`) |
| Inheritance | reuse and extend a type | `class Derived : public Base` |
| Polymorphism | one call, behaviour chosen by the real type | `virtual` functions called through a `Base*` or `Base&` (dynamic); overloading and templates (static) |

### Access specifiers

|  | Same class | Derived class | Outside code |
| --- | --- | --- | --- |
| `public` | yes | yes | yes |
| `protected` | yes | yes | **no** |
| `private` | yes | **no** | **no** |

- Access is checked **per class, not per object**. In `Buffer::Buffer(const Buffer& other)` you may read `other.m_data` even though it is private, because `other` is also a `Buffer`.
- A `friend` function or class can access private members. Friendship is not inherited, not mutual and not transitive. `operator<<` is usually a friend.

### `this`, const member functions and `mutable`

- Inside a member function, `this` is a pointer to the current object; `m_size` really means `this->m_size`.
- `void print() const;` promises not to change the object. Inside it, `this` is `const Buffer*`.
- On a `const` object (or through a `const&`) you can only call `const` member functions. `const Buffer b(3); b.print();` works only because `print()` is `const`.
- A `const` function changing a member is a compile error, unless the member is declared `mutable`.
- Trap: in a `const` function, `m_data[0] = 5;` **compiles** when `m_data` is `int*`. The pointer itself is const, not what it points to (bitwise constness).

### Static members

- `static int count;` is shared by **all** objects of the class, not stored in each one. In C++14 it must be defined once in a `.cpp`: `int Buffer::count = 0;` (or declared `inline static` in C++17).
- A `static` member function has **no `this`**. It cannot read non-static members, and you call it as `Buffer::getCount()`.
- A local `static` variable inside a function is created on the first call and keeps its value between calls. Item 4 uses this to fix the initialization order of globals.

### Object size

- `sizeof` an empty class is **1**, never 0, so two objects always have different addresses.
- Member functions and static members do not add to `sizeof`. A class with virtual functions gains a hidden **vptr** (usually 8 bytes on 64-bit).

## Every kind of constructor

A constructor builds a **new** object, so it never has old data to free. Which constructor runs is decided only by the declaration's form and the kind of argument (lvalue, rvalue or other type).

### The kinds

```cpp
class Buffer {
    int  m_size;
    int* m_data;
public:
    Buffer();                          // default: callable with no arguments
    Buffer(int size);                  // parameterized + implicit CONVERSION from int
    explicit Buffer(int size, int v);  // explicit: no implicit conversions
    Buffer(const Buffer& other);       // copy constructor
    Buffer(Buffer&& other) noexcept;   // move constructor
    Buffer(std::initializer_list<int> l); // list constructor: Buffer b{1,2,3};
};
Buffer::Buffer() : Buffer(10) {}       // delegating constructor (C++11)
```

- **Default constructor**: has no parameters, or all of them have default values (`Buffer(int size = 0)` counts). It is needed for `Buffer b;`, `Buffer arr[5];` and `new Buffer[5]`.
- **Conversion constructor**: any constructor callable with **one** argument, which allows `Buffer b = 5;` and passing `5` where a `Buffer` is expected. `explicit` forbids that; `Buffer b(5);` still works.
- **Copy constructor**: `T(const T&)`. `T(T&)` is also a copy constructor, but it cannot copy `const` objects or temporaries. `T(T)` is illegal.
- **Move constructor**: `T(T&&)`. It steals the pointer and leaves the source empty (`nullptr`). Mark it `noexcept` so `std::vector` moves instead of copying when it grows.
- **Delegating constructor**: calls another constructor of the same class in its initializer list. It cannot also initialize members there.
- Constructors have no return type, cannot be `virtual`, `const` or `static`, and are never inherited automatically.

### Which special function runs?

| Code | What runs |
| --- | --- |
| `Buffer a;` | default constructor (compile error if none exists) |
| `Buffer a();` | **nothing**: declares a function (most vexing parse) |
| `Buffer a(3);` / `Buffer a{3};` | `Buffer(int)` |
| `Buffer a = 3;` | `Buffer(int)` via implicit conversion; **error** if it is `explicit` |
| `Buffer b = a;` / `Buffer b(a);` / `Buffer b{a};` | **copy constructor** |
| `b = a;` (b already exists) | **copy assignment** `operator=` |
| `Buffer b = std::move(a);` | **move constructor** |
| `b = std::move(a);` / `b = Buffer(3);` | **move assignment** |
| `Buffer b = Buffer(3);` | only `Buffer(int)`: the copy or move is elided (guaranteed since C++17; done in practice in C++14 too) |
| `void f(Buffer x); f(a);` | copy constructor for the parameter |
| `f(Buffer(3));` / `f(std::move(a));` | `Buffer(int)` only / move constructor |
| `void g(const Buffer& x); g(a);` | **nothing**: no copy |
| `Buffer h() { Buffer t(3); return t; }` | `Buffer(int)`; the return copy is usually elided (NRVO), otherwise the **move** constructor |
| `Buffer* p = new Buffer(3);` | `Buffer(int)`; the destructor runs only at `delete p;` |
| `Buffer* p;` / `Buffer& r = a;` | **nothing**: no new object |
| `Buffer arr[3];` | default constructor **3 times** |
| `v.push_back(a);` / `v.push_back(Buffer(3));` | copy constructor / `Buffer(int)` + move constructor |
| `catch (Buffer e)` / `catch (const Buffer& e)` | copy constructor / no copy |

### The member initializer list

```cpp
Buffer::Buffer(int size) : m_size(size), m_data(new int[size]) { /* body */ }
```

- Members are **initialized** in the list, before the body runs. Assignments in the body are not initialization: the member was already built, then overwritten (two steps instead of one).
- **Must** use the list for: `const` members, reference members, members without a default constructor, and base classes that need arguments.
- **Initialization order = declaration order in the class**, never the order in the list. `class A { int b; int a; A(int x) : a(x), b(a) {} };` gives `b` a garbage value, because `b` is built first from an uninitialized `a`. GCC warns with `-Wreorder`.
- Since C++11 you can give defaults at the declaration: `int m_size = 0;`. The initializer list overrides them.
- `{}` braces call the `initializer_list` constructor when there is one: `std::vector<int> v(3, 5);` holds `5 5 5`, but `std::vector<int> v{3, 5};` holds `3 5`.

### Construction order

1. Virtual bases, then direct base classes, in the order they are listed after `:` in the class header.
2. Members, in declaration order.
3. The constructor body.

Destruction runs in exactly the **reverse** order: body of `~Derived`, then members, then `~Base`.

- Trap: calling a `virtual` function from a constructor or destructor calls the **base** version, because the derived part does not exist yet (or no longer does).
- If a constructor throws, the object never existed, so **its destructor does not run**. Members and bases that were already built are destroyed. That is why a raw `new` in a constructor can leak, and why RAII members are safer.

## Destructors and RAII

The destructor `~Buffer()` runs automatically when an object's lifetime ends, and it must free what the object owns. RAII (Resource Acquisition Is Initialization) means: take the resource in the constructor, release it in the destructor.

### When does the destructor run?

| Object | Destructor runs |
| --- | --- |
| Local `Buffer b(3);` | at the closing `}` of its block, also on `return`, `break` or an exception |
| `Buffer* p = new Buffer(3);` | only at `delete p;`. Never deleted means a **leak**, and the destructor never runs |
| Global or `static` object | after `main` returns |
| Temporary `Buffer(3)` in an expression | at the end of the full expression (the `;`) |
| Member of an object | right after the owner's destructor body |
| Element of an array or `vector` | when the array or vector is destroyed |
| Object owned by `unique_ptr` / `shared_ptr` | when the (last) owning pointer is destroyed |

### Rules and traps

- One destructor per class: no parameters, no return type, cannot be overloaded.
- The compiler-generated destructor destroys members but **does not `delete` what a pointer member points to**. A class with `int* m_data = new int[n]` needs its own destructor.
- Freeing with the wrong form is UB: `new int[n]` needs `delete[]`, and `new int` needs `delete`.
- After a move, the source holds `nullptr`. Its destructor then runs `delete[] nullptr`, which is safe.
- Never call a destructor by hand on a normal object. It will run again at the `}` (double destruction).
- A destructor should not throw; destructors are implicitly `noexcept`.
- A base class used polymorphically needs a **virtual** destructor (see Inheritance).

### Trace this (typical test question)

```cpp
struct T {
    int id;
    T(int i) : id(i) { std::cout << "C" << id << " "; }
    T(const T& o) : id(o.id + 10) { std::cout << "CC" << id << " "; }
    ~T() { std::cout << "D" << id << " "; }
};
void f(T x) { }
int main() {
    T a(1);
    T b = a;
    f(a);
    { T c(3); }
    T* p = new T(4);
}
```

Output: `C1 CC11 CC11 D11 C3 D3 C4 D11 D1`

- `T b = a;` is the copy constructor, so `b` gets id 11.
- `f(a)` copies `a` into the parameter `x` (id 11), and `x` is destroyed when `f` returns.
- `c` is destroyed at its own `}`.
- `p` is never deleted, so **`D4` never prints** (a leak).
- At the end of `main`, the locals are destroyed in reverse order: `b` (D11), then `a` (D1).

## Shallow copy vs deep copy

A **shallow copy** copies the pointer, so both objects share one heap block. A **deep copy** allocates a new block and copies the contents, so each object owns its own. The compiler-generated copy constructor and `operator=` are always memberwise, which is shallow for raw pointers.

|  | Shallow copy | Deep copy | Move |
| --- | --- | --- | --- |
| Who does it | compiler-generated copy ctor / `operator=` | your own copy ctor / `operator=` | move ctor / move `operator=` |
| New heap block? | no | **yes** | no |
| Source after | unchanged, but **shares** the block | unchanged, independent | empty (`nullptr`, size 0) |
| Change `b[0]` | `a[0]` changes too (aliasing) | `a` is unaffected | `a` has no data left |
| At destruction | **double delete** (UB, often a crash) | each frees its own block | only `b` frees the block |
| `a.m_data == b.m_data` | **true** | false | `a.m_data == nullptr` |

![Memory after Buffer b = a / std::move(a): shallow copy, deep copy, move](shallow-deep-move.png)

Only the shallow copy leaves two owners pointing at one block. That shared block is what turns into a double delete when the second destructor runs.

### The bug, step by step

```cpp
class Bad {
    int* m_data;
public:
    Bad(int n) : m_data(new int[n]) {}
    ~Bad() { delete[] m_data; }
    // no copy constructor, no operator= : the compiler writes shallow ones
};
int main() {
    Bad a(5);
    Bad b = a;   // shallow: b.m_data == a.m_data
    Bad c(3);
    c = a;       // shallow: c's own block LEAKS, c.m_data == a.m_data
}                // ~c, ~b, ~a all delete[] the same block: triple delete, UB
```

The generated `operator=` causes two bugs at once: a **leak** (the target's old block is lost) and **aliasing**, which later becomes a double delete.

### The fix: a deep copy (from our tema1)

```cpp
Buffer::Buffer(const Buffer& other)
    : m_size(other.m_size), m_data(new int[other.m_size]) {  // NEW block
    for (int i = 0; i < m_size; i++) m_data[i] = other.m_data[i]; // copy CONTENT
}
```

### Where shallow copies hide

- Passing a `Bad` **by value** to a function: the parameter is a shallow copy, and its destructor frees the caller's block when the function returns. The caller is left with a dangling pointer.
- **Returning** by value when no copy elision happens.
- `std::vector<Bad> v; v.push_back(a);` and vector reallocation copy the elements.
- Copying an object that holds a **reference member** or a `shared_ptr`. Both copies point to the same thing by design; that is shared ownership, not a bug.
- `std::string`, `std::vector` and `unique_ptr` members are **safe**: their own copy (or deleted copy) is used, and a `vector` member is deep-copied automatically. This is the Rule of Zero.

### Quick decision

- The class owns a raw resource (`new`, a file, a lock) → write all of the Rule of Three or Five, or forbid copying with `= delete`.
- The class holds only values, `std::string`, `std::vector` or smart pointers → write none of them (Rule of Zero). The generated versions are already correct.

## Assignment operators and the Rules of 3, 5 and 0

`operator=` changes an object that **already exists**, so unlike a constructor it must first deal with the old resource. It returns `*this` by reference (Item 10) and must survive `a = a` (Item 11).

### Constructor or assignment?

```cpp
Buffer b2(b1);    // copy constructor: b2 is new
Buffer b3 = b1;   // copy constructor: still a declaration
b3 = b1;          // copy assignment: b3 already exists
b3 = std::move(b1); // move assignment
```

### Copy assignment, three safe versions (Item 11)

```cpp
// 1. Identity test: handles a = a, but NOT exception-safe
Buffer& Buffer::operator=(const Buffer& rhs) {
    if (this == &rhs) return *this;
    delete[] m_data;                  // if new throws next, m_data dangles
    m_size = rhs.m_size;
    m_data = new int[m_size];
    std::copy(rhs.m_data, rhs.m_data + m_size, m_data);
    return *this;                     // Item 10
}

// 2. Careful ordering: copy first, delete after. Safe for a = a AND if new throws
int* newData = new int[rhs.m_size];
std::copy(rhs.m_data, rhs.m_data + rhs.m_size, newData);
delete[] m_data;
m_data = newData; m_size = rhs.m_size;
return *this;

// 3. Copy-and-swap: the copy constructor does the work, the temporary frees the old data
Buffer& Buffer::operator=(Buffer rhs) {   // by value = a copy (or a move)
    swap(rhs);                            // swap pointers and sizes
    return *this;
}                                         // rhs dies here and frees the OLD data
```

- The naive version without a test (`delete[] m_data; m_data = copy of rhs.m_data`) **breaks on `a = a`**: it deletes the data, then copies from the freed block (UB).
- Self-assignment hides in `a[i] = a[j]` when `i == j`, in `*p = *q` when `p == q`, and through references to the same object.
- Item 11's rule: an exception-safe `operator=` usually handles self-assignment as well.

### Item 10: return `*this` by reference

- `x = y = z = 15;` parses as `x = (y = (z = 15));`, so each `=` must return the left object.
- The convention also applies to `+=`, `-=`, `*=` and to `operator=(int)`.
- Returning by **value** (`Buffer operator=`) still compiles, but makes an extra copy, and `(a = b) = c` then changes a temporary instead of `a`.
- Returning `void` breaks chaining: `a = b = c` no longer compiles.

### Move assignment

```cpp
Buffer& Buffer::operator=(Buffer&& rhs) noexcept {
    if (this != &rhs) {
        delete[] m_data;        // the target already owns data: free it or it LEAKS
        m_data = rhs.m_data;    // steal
        m_size = rhs.m_size;
        rhs.m_data = nullptr;   // leave the source empty but valid
        rhs.m_size = 0;
    }
    return *this;
}
```

|  | Copy ctor | Move ctor | Copy `operator=` | Move `operator=` |
| --- | --- | --- | --- | --- |
| Parameter | `const T&` | `T&&` | `const T&` | `T&&` |
| Allocates a new block? | yes | no | yes | no |
| Frees an old block? | no (nothing old) | no (nothing old) | **yes** | **yes** |
| Self-check needed? | no | no | yes (or a safe order) | yes |
| Source after | unchanged | empty | unchanged | empty |
| Returns | nothing | nothing | `T&` (`*this`) | `T&` (`*this`) |

### Rule of Three, Five and Zero

- **Rule of Three**: if you write any one of destructor, copy constructor or copy assignment, you almost certainly need all three.
- **Rule of Five** (C++11): those three plus the move constructor and move assignment.
- **Rule of Zero**: use `std::vector`, `std::string` and `unique_ptr` instead of raw pointers and write **none** of the five.
- The move operations and swap should be `noexcept`. Without it, `std::vector` copies elements instead of moving them when it grows.

## What the compiler writes for you (Items 5 and 6)

The compiler can generate six special member functions: the default constructor, destructor, copy constructor, copy assignment, move constructor and move assignment. They are `public` and `inline`, and are created only if used. What you **declare** decides which ones you get, and `= default` and `= delete` both count as declaring.

### The generation table (from the course appendix)

| You declared | default ctor | dtor | copy ctor | copy `=` | move ctor | move `=` |
| --- | --- | --- | --- | --- | --- | --- |
| nothing | generated | generated | generated | generated | generated | generated |
| any constructor | **not declared** | generated | generated | generated | generated | generated |
| destructor | generated | yours | generated\* | generated\* | **not declared** | **not declared** |
| copy constructor | **not declared** | generated | yours | generated\* | **not declared** | **not declared** |
| copy assignment | generated | generated | generated\* | yours | **not declared** | **not declared** |
| move constructor | **not declared** | generated | **deleted** | **deleted** | yours | **not declared** |
| move assignment | generated | generated | **deleted** | **deleted** | **not declared** | yours |

\* generated, but deprecated.

### Rules to memorize

1. **Any** constructor you declare (including a copy or move constructor) removes the implicit default constructor.
2. The destructor is always generated if you do not write one. It does **not** free what raw pointers point to.
3. Declaring a destructor or either copy operation **removes the moves**. `std::move(x)` then silently **copies**. Even `~T() = default;` does this.
4. Declaring either move operation makes **both copy operations deleted**, so the class becomes move-only.
5. The generated copies and moves work **memberwise**: each member is copied or moved with its own copy or move. For a raw pointer, that copies the address.
6. A `const` built-in member or a **reference** member deletes the generated copy **and move assignment**, and the default constructor. The copy constructor still works, because constructing is initializing, not assigning.
7. A member or base without a default constructor deletes the implicit default constructor.
8. A derived class gets a special function only if all its bases and members have it accessible. If the base copy constructor is `private` or deleted, the derived one is deleted too.
9. Built-in members are left **uninitialized** by the generated default constructor: `Simple a;` holds garbage, while `Simple b{};` is zeroed.

### Forbidding functions (Item 6)

```cpp
// C++11 and later: = delete. Error at compile time, everywhere.
class HomeForSale {
public:
    HomeForSale() = default;
    HomeForSale(const HomeForSale&) = delete;
    HomeForSale& operator=(const HomeForSale&) = delete;
};

// C++98 (the book): declare private and NEVER define
class Uncopyable {
protected:
    Uncopyable() {}
    ~Uncopyable() {}
private:
    Uncopyable(const Uncopyable&);            // no body
    Uncopyable& operator=(const Uncopyable&); // no body
};
class HomeForSale : private Uncopyable { };
```

| Who tries to copy | private and undefined (C++98) | `= delete` (C++11) |
| --- | --- | --- |
| outside code | compile error (private) | compile error (deleted) |
| a member function or friend | **link error** (no definition) | compile error |
| a derived class (`Uncopyable` base) | compile error: the derived copy cannot call the private base one | compile error |

- `= delete` can forbid **any** function, for example an unwanted conversion: `void f(double) = delete;` blocks `f(3.5)` while `f(int)` still works.
- `= default` asks for the compiler's version explicitly, for example `virtual ~Base() = default;`.

## Inheritance, virtual functions and interfaces

Public inheritance means "is-a": a `Derived` object contains a `Base` sub-object and can be used wherever a `Base&` or `Base*` is expected. Dynamic polymorphism needs **three** things: a `virtual` function, an override in the derived class, and a call through a **pointer or reference**.

### Static vs dynamic binding

```cpp
struct Animal { void name() { cout << "Animal"; }   virtual void speak() { cout << "..."; } virtual ~Animal() = default; };
struct Dog : Animal { void name() { cout << "Dog"; } void speak() override { cout << "Woof"; } };

Dog d;
Animal* p = &d;  Animal& r = d;  Animal a = d;   // a is a SLICED copy
p->name();   // "Animal": not virtual, so the STATIC type decides
p->speak();  // "Woof": virtual, so the DYNAMIC type decides
r.speak();   // "Woof"
a.speak();   // "...": a is a real Animal object (slicing)
```

### Inheritance traps

| Trap | What happens |
| --- | --- |
| **Slicing**: `Base b = derived;`, pass or catch `Base` by value, `vector<Base>` | only the `Base` part is copied; virtual calls go to `Base` versions |
| `delete basePtr;` with a **non-virtual** destructor | UB: usually only `~Base` runs, and the derived part leaks |
| A virtual call inside a constructor or destructor | calls the version of the class being built or destroyed (the base), never the derived override |
| A signature mismatch (`speak() const` vs `speak()`) | creates a **new** function that hides the base one instead of overriding it; `override` turns this into a compile error |
| Name hiding: `Derived::f(int)` | hides **all** `Base::f` overloads; `d.f("x")` then fails. Bring them back with `using Base::f;` |
| Default arguments on a virtual function | taken from the **static** type: `p->f()` uses `Base`'s default with `Derived`'s body |
| A `private` base member | exists inside the derived object but cannot be named in `Derived`; use `protected` or a getter |
| A base without a default constructor | **must** be called in the derived initializer list: `Derived(int x) : Base(x) {}` |
| Copy constructor / `operator=` in `Derived` (Item 12) | must call `Base(other)` and `Base::operator=(other)`, or the base part is default-built or left unchanged |

### Item 12: copy all parts of an object (tema3)

```cpp
NamedBuffer::NamedBuffer(const NamedBuffer& o)
    : Buffer(o),          // WITHOUT this, Buffer's DEFAULT ctor runs: wrong data
      m_id(o.m_id) {}

NamedBuffer& NamedBuffer::operator=(const NamedBuffer& o) {
    if (this == &o) return *this;
    Buffer::operator=(o); // WITHOUT this, the Buffer part keeps its OLD data
    m_id = o.m_id;
    return *this;
}
```

- When you add a new member, update **both** copying functions.
- Never implement the copy constructor by calling `operator=`, or the reverse. Put shared code in a private helper function instead.
- `Buffer(o)` accepts a `NamedBuffer` because a derived object binds to `const Buffer&`.

### Abstract classes and interfaces

```cpp
class IPrintable { public: virtual void print() const = 0; virtual ~IPrintable() {} };
class Shape : public IPrintable {
public:
    virtual double area() const = 0;       // pure virtual: Shape is ABSTRACT
    virtual std::string name() const;      // virtual, with a default body
};
class Circle : public Shape { /* overrides area(); NOW it is concrete */ };
```

- A class with at least one pure virtual function (`= 0`) is **abstract**: `Shape s;` is a compile error. `Shape* p` and `Shape& r` are fine.
- A derived class that does not override **every** pure virtual function is also abstract.
- An **interface** is a class with only pure virtual functions and a virtual destructor.
- A pure virtual function can still have a body, called as `Base::f()`. A pure virtual destructor **must** have one.
- `final` on a function forbids overriding it; on a class, it forbids deriving from it.

### Under the hood

- Each polymorphic class has a **vtable** (a table of function pointers). Each object holds a hidden **vptr** to its class's vtable, which is why `sizeof` grows.
- A virtual call costs one indirect jump. Constructors cannot be virtual; destructors should be, in polymorphic bases.

### Inheritance kinds

| Base member | `public` inheritance | `protected` inheritance | `private` inheritance |
| --- | --- | --- | --- |
| `public` | public | protected | private |
| `protected` | protected | protected | private |
| `private` | not accessible | not accessible | not accessible |

- Only **public** inheritance lets outside code convert `Derived*` to `Base*`. `class D : B` defaults to **private**; `struct D : B` defaults to public.
- Private inheritance means "implemented in terms of" (like `: private Uncopyable`). Prefer composition (a member) for "has-a".
- Construction order: bases first, in the order **listed in the class header**, then members, then the body.
- **Diamond**: `D : B, C` where `B : A` and `C : A` gives **two** `A` sub-objects. With `B : virtual A` and `C : virtual A` there is one shared `A`, and the most derived class constructs it.

## Operator overloading and namespaces

An operator is just a function named `operator@`. `a + b` means `a.operator+(b)` (member) or `operator+(a, b)` (non-member). For a member, the left operand is `*this`.

### Signatures to know

```cpp
class Buffer {
public:
    Buffer& operator=(const Buffer& o);        // must be a member; returns *this
    Buffer& operator=(Buffer&& o) noexcept;    // must be a member
    Buffer& operator+=(const Buffer& o);       // returns *this
    Buffer  operator+(const Buffer& o) const;  // returns a NEW object by value
    int&       operator[](int i);              // must be a member; reference allows b[0] = 5
    const int& operator[](int i) const;        // const overload for const objects
    Buffer& operator++();                      // prefix ++b: returns the new value by reference
    Buffer  operator++(int);                   // postfix b++: dummy int, returns the OLD value by value
    bool operator==(const Buffer& o) const;    // comparisons return bool
    friend std::ostream& operator<<(std::ostream& out, const Buffer& b); // non-member
};
```

### Rules and traps

- **Must be members**: `=`, `[]`, `()`, `->`.
- **Must be non-members**: `<<` and `>>` with streams, because the left operand is `std::ostream`. They return the stream **by reference** so `cout << a << b` chains.
- Use a non-member (often a `friend`) when the left operand is not your class: `10 + c` needs `operator+(int, const C&)`.
- **Cannot be overloaded**: `::`, `.`, `.*`, `?:`, `sizeof`, `typeid`. You cannot invent new operators, change precedence or arity, or overload operators for built-in types only.
- Do not overload `&&`, `||` or `,`: the overloaded versions lose short-circuit evaluation.
- `+` returns by **value** (a new object). `+=`, `=`, prefix `++` return by **reference** (`*this`). Returning a reference to a local result from `+` creates a dangling reference.
- Mark operators that do not modify the object `const`; otherwise they fail on `const` objects.
- Define `!=` through `==`. `std::sort`, `std::set` and `std::map` need `operator<`.
- `operator()` makes a **functor**, an object that can be called like a function and keeps state. A lambda is the short form.
- A one-argument constructor is a conversion: with `Buffer(int)` not `explicit`, `b + 5` may silently build `Buffer(5)`.

### Namespaces (tema5 uses `memorie::Buffer` and `forme::Shape`)

```cpp
namespace memorie { class Buffer { /*...*/ }; }
namespace memorie { void helper(); }   // a namespace can be REOPENED, also in another file
memorie::Buffer b(3);                  // qualified name
using memorie::Buffer;                 // using-declaration: brings ONE name
using namespace memorie;               // using-directive: brings ALL names
namespace m = memorie;                 // alias
namespace a::b { }                     // nested (C++17)
namespace { int hidden; }              // unnamed: visible only in this .cpp file
```

- A namespace is only a named scope: no access control and no runtime cost.
- Never put `using namespace` in a **header**: every file that includes it receives all the names.
- Two using-directives that bring the same name make every unqualified use of it **ambiguous**.
- An unnamed namespace gives internal linkage, the modern replacement for a file-level `static`.
- **ADL** (argument-dependent lookup): `operator<<(std::cout, b)` and `swap(a, b)` are found in the namespace of the argument's type. That is why operators live in the same namespace as their class.
- `::x` refers to the global `x`, even when a local `x` hides it.

## Resource management: smart pointers, locks and threads (Items 13, 14)

Hand every resource to an owning object as soon as you get it (RAII). That object's destructor then releases it however the block ends: normally, by `return` or by an exception.

### Item 13: objects manage resources

```cpp
void f() {
    Investment* p = createInvestment();
    ...                 // an early return or an exception here...
    delete p;           // ...skips this line: LEAK
}
void g() {
    std::unique_ptr<Investment> p(createInvestment());
    ...
}                       // ~unique_ptr deletes it, ALWAYS
```

|  | `unique_ptr<T>` | `shared_ptr<T>` | `auto_ptr<T>` (the book) |
| --- | --- | --- | --- |
| Owners | exactly one | many (reference count) | one |
| Copy | **compile error** | allowed: count + 1 | allowed, but **silently empties the source** |
| Move | `p2 = std::move(p1);` then `p1` is null | allowed | n/a |
| Deletes the object when | it is destroyed or reset | the **last** owner is destroyed | it is destroyed |
| Create with | `std::make_unique<T>(args)` (C++14) | `std::make_shared<T>(args)` | n/a |
| Status | normal choice | shared ownership | **removed in C++17** |

- `s.use_count()` gives the number of `shared_ptr` owners. Copying increments it; destroying or resetting a copy decrements it.
- Arrays: prefer `std::vector`. `unique_ptr<T[]>` calls `delete[]`; plain `unique_ptr<T>` on an array calls the wrong `delete`.
- Never give the same raw pointer to two smart pointers: `shared_ptr<T> a(raw), b(raw);` creates two separate counts, so the object is deleted twice.
- Two `shared_ptr`s pointing to each other form a **cycle** and never reach zero (a leak). `weak_ptr` breaks the cycle.

### Item 14: what should copying an RAII object do?

| Strategy | How | Fits |
| --- | --- | --- |
| **Prohibit copying** | `= delete` / `Uncopyable` | a lock (`Lock`, `std::lock_guard`), a thread, a file handle |
| **Reference-count** | hold a `shared_ptr` (custom deleter, e.g. `unlock` instead of `delete`) | a resource shared by several owners |
| **Deep copy** | copy the resource itself | memory: `std::string`, our `Buffer` |
| **Transfer ownership** | move only | `unique_ptr`, `std::thread` |

The trap: with the compiler-generated copy, `Lock l2(l1);` holds the same mutex pointer as `l1`, so the mutex is **unlocked twice**.

### Threads, mutexes and semaphores (Lab 8, tema6)

```cpp
std::mutex m;
int counter = 0;
void work() {
    for (int i = 0; i < 1000; i++) {
        std::lock_guard<std::mutex> lock(m);   // lock() now, unlock() at }
        counter++;
    }
}
std::thread t1(work), t2(work);
t1.join(); t2.join();                          // counter == 2000
```

- Without the mutex, `counter++` (read, add, write) from two threads is a **data race**: UB, usually a final value below 2000.
- `std::lock_guard` and `std::unique_lock` are RAII locks: the mutex is unlocked even if an exception is thrown. Manual `m.lock()` followed by an exception leaves the mutex locked forever (deadlock).
- A `std::thread` must be `join()`ed or `detach()`ed before it is destroyed, otherwise `std::terminate` is called. `std::thread` is move-only.
- Arguments to `std::thread` are **copied**. To pass a reference, use `std::ref(x)`.
- `std::counting_semaphore<N>` (C++20) lets up to N threads in at once: `acquire()` decrements and blocks at 0, `release()` increments. A binary semaphore (N = 1) behaves like a mutex, but any thread may release it.
- **Deadlock**: two threads lock two mutexes in opposite orders. Always lock in the same order, or use `std::scoped_lock(m1, m2)`.
- Sharing a `shared_ptr` across threads keeps the object alive while any thread holds a copy. The count is thread-safe; the object itself is **not** automatically protected.

## Overloading, default arguments and templates

Overloading is resolved at **compile time** from the arguments' types. Templates generate a separate function or class for every type they are used with, also at compile time.

### What makes overloads different

| Differs by | Valid overload? |
| --- | --- |
| number, types or order of parameters | **yes** |
| `const` on a member function (`get()` vs `get() const`) | **yes** (chosen by the object's constness) |
| `T&` vs `const T&` parameter | **yes** |
| return type only: `int k(int);` vs `double k(int);` | **no**: error |
| top-level `const` on a by-value parameter: `f(int)` vs `f(const int)` | **no**: same function |
| a `typedef` of the same type | **no**: same function |

### Resolution ranks and ambiguity (course Part 1, Example 7)

The compiler ranks each conversion: **exact match** > **promotion** (`char`→`int`, `float`→`double`) > **standard conversion** (`int`→`double`, `long`→`int`) > **user-defined** (constructor or conversion operator). Two equally good candidates make the call **ambiguous**, which is a compile error.

```cpp
void f(int);  void f(double);
f(10.5f);   // f(double): float -> double is a promotion
f('a');     // f(int): char -> int is a promotion
f(10L);     // ERROR: long->int and long->double are both conversions

void g(int);  void g(int&);
g(5);       // g(int): a temporary cannot bind to int&
int x; g(x); // ERROR: both are exact matches

void h(int);  void h(int, int = 2);
h(1);       // ERROR: both can take one argument
```

### Default arguments

- Only **trailing** parameters can have defaults: `void f(int a, int b = 2);` is valid, `void f(int a = 1, int b);` is not.
- Write the default **once**, in the declaration (the header), not again in the `.cpp` definition.
- `Buffer(int size = 0)` makes the constructor a default constructor as well.

### Templates

```cpp
template <typename T>
T maximum(T a, T b) { return a > b ? a : b; }
maximum(3, 7);           // T = int, deduced
maximum(3, 2.5);         // ERROR: T deduced as int AND double; no conversions in deduction
maximum<double>(3, 2.5); // OK: explicit argument

template <typename T, int N>   // non-type parameter: N is a compile-time constant
class Array { T data[N]; };
Array<int, 5> a;  Array<int, 6> b;   // DIFFERENT, unrelated types
```

- A template is a recipe: nothing is compiled until it is **instantiated**. `Box<int>` and `Box<std::string>` are unrelated classes.
- Write templates **entirely in headers**. The compiler needs the body at the point of use; a template body in a `.cpp` causes link errors.
- A template requires every operation used in its body (`>`, copying, ...). `maximum("abc", "abd")` compiles but compares **addresses** (`const char*`).
- For one special type, prefer a normal **overload** to specializing a function template. Function templates have no partial specialization; class templates have both full and partial.
- Virtual functions choose behaviour at **run time** and need a common base. Templates choose at **compile time** and need none.

## Exceptions

`throw` skips the rest of the `try` block, and the **first** matching `catch` runs. While the exception travels up, every local object of the functions it leaves is destroyed (**stack unwinding**), which is why RAII objects never leak.

```cpp
try {
    Buffer b(3);                              // destroyed during unwinding
    throw std::out_of_range("index");
    std::cout << "never printed";
}
catch (const std::out_of_range& e) { std::cout << e.what(); } // most derived FIRST
catch (const std::exception& e)    { /* base class */ }
catch (...)                        { throw; }                   // anything; rethrow the SAME object
```

### Rules and traps

- Matching is **exact** with no arithmetic conversions: `throw 5;` is **not** caught by `catch (double)`. Derived-to-base conversion is allowed.
- Handlers are tried **in order**. Put derived classes before base classes, or the base handler catches everything and the derived one is unreachable.
- **Throw by value, catch by `const` reference**. Catching by value copies the exception and **slices** a derived one.
- `throw;` rethrows the original object. `throw e;` throws a **copy** of `e` with `e`'s static type, which can slice it.
- If a **constructor throws**, the object never existed: its destructor does **not** run. Members and bases that were already built are destroyed. Raw `new` inside such a constructor leaks; RAII members do not.
- An exception that leaves a `noexcept` function, or that nobody catches, calls `std::terminate`.
- Destructors are implicitly `noexcept`. Throwing from a destructor during unwinding means two active exceptions, so the program terminates.
- `new` throws `std::bad_alloc` on failure. `new (std::nothrow) T` returns `nullptr` instead.
- `dynamic_cast` to a reference throws `std::bad_cast`; `typeid(*p)` with a null polymorphic `p` throws `std::bad_typeid`.

### Exception-safety guarantees

| Guarantee | Promise | Example |
| --- | --- | --- |
| No-throw | never throws | destructors, `swap`, move operations marked `noexcept` |
| Strong | on failure, the state is exactly as before (commit or rollback) | copy-and-swap `operator=`; careful ordering (copy first, delete after) |
| Basic | on failure, nothing leaks and objects stay valid, but values may change | the minimum every function should give |
| None | may leak or corrupt | `delete[] m_data; m_data = new int[n];` when `new` throws |

The standard exceptions are `std::exception` (base, `what()`) → `std::logic_error` (`invalid_argument`, `out_of_range`, `length_error`) and `std::runtime_error` (`overflow_error`, `range_error`), plus `bad_alloc`, `bad_cast` and `bad_typeid`.

## RTTI and the four casts

Virtual functions **act** on an object's real type; RTTI (`typeid`, `dynamic_cast`) **identifies** it. `dynamic_cast` needs a **polymorphic** class (one with at least one virtual function), and `typeid` reports the dynamic type only for such classes.

| Cast | Checked? | Used for | On failure |
| --- | --- | --- | --- |
| `static_cast<T>(x)` | compile time only | numbers, enums, `void*` → `T*`, an upcast, a downcast you are **sure** about | no check: a wrong downcast is UB |
| `dynamic_cast<D*>(basePtr)` | **run time**; needs a polymorphic source | a safe downcast or cross-cast | returns `nullptr` (pointer) / throws `std::bad_cast` (reference) |
| `const_cast<T>(x)` | compile time | add or remove `const` / `volatile` only | writing to an object that was **defined** `const` is UB |
| `reinterpret_cast<T>(x)` | none | bit-level: pointer ↔ integer, unrelated pointer types | almost everything is implementation-defined or UB |
| C-style `(T)x` | none | silently picks one of the above | avoid it |

```cpp
Base* p = new Derived;
if (Derived* d = dynamic_cast<Derived*>(p)) { d->onlyInDerived(); } // test the result!
Derived& r = dynamic_cast<Derived&>(*p);   // throws std::bad_cast if wrong

typeid(*p) == typeid(Derived)   // true: polymorphic object, so the DYNAMIC type
typeid(p)  == typeid(Base*)     // true: a pointer always gives its STATIC type
```

- `typeid` on an object of a **polymorphic** class gives the dynamic type. On anything else, and on **every pointer**, it gives the static type.
- `typeid` ignores references and top-level `const`. `type_info::name()` is implementation-defined, so compare with `==`.
- `dynamic_cast` answers "can it be used as a `T`?" (a derived-of-derived passes). `typeid ==` answers "is it exactly a `T`?". Often a virtual function avoids the test entirely.
- `dynamic_cast` and `typeid` cost time at run time. The other casts cost nothing at run time.
- Prefer `mutable` to `const_cast` for caches and counters inside `const` functions.

## Lambdas and function pointers

A lambda `[capture](params) -> ret { body }` is an object of a unique, unnamed class (a closure). By-value captures become **copied members**, by-reference captures become **reference members**, and the body becomes a `const operator()`.

### Capture forms

| Capture | Meaning |
| --- | --- |
| `[]` | nothing captured; the **only** kind that converts to a plain function pointer |
| `[x]` | copy of `x`, taken **when the lambda is created**; read-only unless `mutable` |
| `[&x]` | reference to `x`: sees later changes, and **dangles** if `x` dies first |
| `[=]` / `[&]` | everything used, by copy / by reference |
| `[=, &y]` / `[&, x]` | default first, then the exceptions |
| `[this]` / `[*this]` | the object by pointer / a copy of the object (C++17) |
| `[p = std::move(ptr)]` | init capture (C++14): moves a `unique_ptr` in; `ptr` becomes null |

### Trace these

```cpp
int x = 1;
auto byVal = [x]  { return x; };
auto byRef = [&x] { return x; };
x = 10;
byVal();   // 1: the copy was taken at creation
byRef();   // 10: it reads the current x

auto counter = [n = 0]() mutable { return ++n; };
counter(); counter();          // 1, then 2: state lives in the closure
auto c2 = counter;             // copies the STATE (n == 2)
c2(); counter();               // 3 and 3: the two copies count independently

[x] { x++; };                  // ERROR: operator() is const; needs mutable

std::function<int()> make() {
    int local = 5;
    return [&local] { return local; };   // DANGLING: local dies when make() returns
}
```

- Each lambda expression has its own type: use `auto`, a template parameter or `std::function<R(Args)>`. Two identical lambdas still have **different** types.
- Capturing by reference is fine for a lambda used immediately (passed to `std::sort` or `for_each`). Capture by value if the lambda is **stored or returned**.
- Member variables cannot be captured by name. Capture `this` (or `*this`); `[=]` captures `this` implicitly, which is deprecated in C++20.
- `mutable` changes the lambda's own copies, never the original variables.

### Function pointers

```cpp
int add(int a, int b) { return a + b; }
int (*fp)(int, int) = add;   // or &add
fp(2, 3);                    // 5; (*fp)(2, 3) is equivalent
using BinOp = int(*)(int, int);
BinOp table[] = { add, sub }; // a table of functions can replace a switch
int (*f2)(int, int) = [](int a, int b) { return a * b; }; // OK: no captures
```

- The signature must match **exactly**. With overloads, the target pointer type picks one.
- A pointer to a **member** function needs an object: `(obj.*pmf)(args)` or `(ptr->*pmf)(args)`. A static member function gives an ordinary function pointer.

## Effective C++ items and your homework

Every lab maps to a few items from Scott Meyers' *Effective C++*, and each item has one sentence worth memorizing word for word.

| Item | Rule | The trap it prevents |
| --- | --- | --- |
| 4 | Initialize objects before they are used | reading a garbage local `int`; list order ≠ declaration order; global statics in different `.cpp` files built in an unknown order (fix: a function returning a local `static`) |
| 5 | Know what functions C++ silently writes and calls | forgetting that the generated copy is shallow; `operator=` deleted for `const` or reference members; any constructor removes the default one |
| 6 | Explicitly disallow compiler-generated functions you do not want | copying something unique (a lock, a home); C++98: private and undefined / `Uncopyable`, C++11: `= delete` |
| 10 | Have assignment operators return a reference to `*this` | `a = b = c` not compiling; also applies to `+=`, `-=` |
| 11 | Handle assignment to self in `operator=` | `delete` then copying from freed memory on `a = a`; fixes: identity test, copy first and delete after, copy-and-swap |
| 12 | Copy all parts of an object | a derived copy that forgets `Base(o)` / `Base::operator=(o)`, or a newly added member |
| 13 | Use objects to manage resources | a `delete` skipped by an early `return` or an exception; use `unique_ptr` / `shared_ptr` (RAII) |
| 14 | Think carefully about copying behaviour in resource-managing classes | a copied lock unlocking twice; choose: prohibit, reference-count, deep copy or transfer ownership |

### Homework map (this repo)

| Folder | Lab | What it demonstrates | Classes |
| --- | --- | --- | --- |
| `tema1` | Lab 3 | constructor, destructor freeing the heap, deep-copy copy constructor, move constructor | `Buffer` |
| `tema2` | Lab 4: Items 4-6 | initializer list, compiler-generated functions on `Point`, copying forbidden with `= delete` | `Buffer`, `Point` |
| `tema3` | Lab 5: Items 10-12 | `operator=` returning `*this`, `a = b = c`, self-assignment check, derived class copying its base part | `Buffer`, `NamedBuffer` |
| `tema4` | Lab 6: Items 13-14 | `unique_ptr` freeing memory after an exception, `Lock` (no copy), deep copy, `shared_ptr` count, `unique_ptr` move | `Buffer`, `Lock` |
| `tema5` | Lab 7 | copy and move assignment, `+`, `[]`, `<<`, interface + abstract class + 2 subclasses, namespaces | `memorie::Buffer`, `forme::Shape`, `Circle`, `Rectangle` |
| `tema6` | Lab 8 | threads, `counting_semaphore`, `lock_guard`, RAII semaphore guard, `unique_ptr` / `shared_ptr` | `Counter`, `SemaphoreGuard` |

## Practice: trap questions with answers

Cover the answer line, pick a letter, then check. Each answer names the rule, so a wrong guess points to the section to reread.

### References and copies

**Q1.** What does this print?

```cpp
int a = 1, b = 2;
int& r = a;
r = b;
b = 5;
std::cout << a << " " << r << " " << b;
```

A) `1 2 5` · B) `2 2 5` · C) `5 5 5` · D) compile error

**Answer: B.** `r = b` copies the **value** 2 into `a`; a reference is never re-seated. Changing `b` later does not affect `a`.

**Q2.** Which line compiles? (`x` is an `int` variable)

A) `int& r;` · B) `int& r = 5;` · C) `const int& r = 5;` · D) `int&& r = x;`

**Answer: C.** A reference must be initialized (A). A non-const lvalue reference cannot bind a temporary (B). `int&&` cannot bind an lvalue (D).

**Q3.** `Buffer` has a deep-copy copy constructor and copy assignment. How many times does each run?

```cpp
Buffer a(3);
Buffer b = a;
Buffer c(a);
c = b;
```

A) 0 copy ctor, 3 assignments · B) 1 copy ctor, 2 assignments · C) 2 copy ctors, 1 assignment · D) 3 copy ctors

**Answer: C.** ` =  ` in a declaration is construction; only `c = b` (c already exists) is assignment.

**Q4.** `class Bad { int* p; public: Bad() : p(new int(1)) {} ~Bad() { delete p; } };` with no copy functions declared. What happens?

```cpp
Bad a;
{ Bad b = a; }
```

A) Each object owns its own `int` · B) compile error · C) `b`'s destructor frees `a`'s `int`; `a.p` dangles and is deleted again at the end of `main` (UB) · D) memory leak only

**Answer: C.** The generated copy constructor is shallow: it copies the address, so the block is deleted twice.

**Q5.** Same `Bad` class. `Bad a, c; c = a;` What is wrong?

A) nothing · B) only a double delete · C) `c`'s original `int` leaks **and** `a` and `c` share one `int` (double delete later) · D) compile error

**Answer: C.** The generated `operator=` overwrites `c.p` without freeing the old block, and copies the address.

**Q6.** `void f(Buffer& b);` Which call compiles?

A) `f(Buffer(3));` · B) `f(b1);` where `b1` is a `Buffer` variable · C) `f(3);` · D) all of them

**Answer: B.** A temporary (A, or C after conversion) cannot bind to a non-const `Buffer&`. With `const Buffer&`, all three would compile (C only if `Buffer(int)` is not `explicit`).

### Constructors

**Q7.** What is printed?

```cpp
struct X {
    X()                    { std::cout << "C"; }
    X(const X&)            { std::cout << "K"; }
    X& operator=(const X&) { std::cout << "A"; return *this; }
    ~X()                   { std::cout << "D"; }
};
int main() { X a; X b(a); X c; c = a; }
```

A) `CKCADDD` · B) `CKKADDD` · C) `CKCAD` · D) `CCCADDD`

**Answer: A.** `a` is C, `b(a)` is K, `c` is C, `c = a` is A, then three destructors in reverse order (c, b, a).

**Q8.** `class A { public: A(int x) {} };` What does `A obj;` do?

A) calls `A(0)` · B) uses a generated default constructor · C) compile error · D) leaves `obj` uninitialized

**Answer: C.** Declaring **any** constructor removes the implicit default constructor.

**Q9.** What is `b` after `A obj(5);`?

```cpp
class A {
    int b;
    int a;
public:
    A(int x) : a(x), b(a + 1) {}
};
```

A) 6 · B) 1 · C) an indeterminate value (UB to read) · D) compile error

**Answer: C.** Members are initialized in **declaration** order: `b` first, from an uninitialized `a`.

**Q10.** `explicit Buffer(int n);` Which line fails to compile?

A) `Buffer b(5);` · B) `Buffer b{5};` · C) `Buffer b = 5;` · D) `Buffer b = Buffer(5);`

**Answer: C.** `explicit` forbids the implicit conversion that copy-initialization needs.

**Q11.** What does `Buffer b();` do?

A) default-constructs `b` · B) value-initializes `b` · C) declares a function `b` returning `Buffer`; no object is created · D) compile error

**Answer: C.** The most vexing parse. Use `Buffer b;` or `Buffer b{};`.

**Q12.** Why must the copy constructor be `Buffer(const Buffer& o)` and not `Buffer(Buffer o)`?

A) for speed only · B) passing by value would itself call the copy constructor, endlessly; the compiler rejects it · C) `const` is optional, so either works · D) to allow moving

**Answer: B.**

**Q13.** `Buffer` has only `Buffer(int)`. What does `Buffer arr[3];` do?

A) builds 3 buffers of size 0 · B) compile error: no default constructor · C) builds nothing · D) builds 1 buffer

**Answer: B.** Arrays default-construct every element.

**Q14.** `Buffer f(Buffer x) { return x; }` and `Buffer a(3); Buffer b = f(a);` Which special functions run (C++11 or later)?

A) copy constructor twice · B) copy constructor for `x`, then the move constructor for the return · C) only the move constructor · D) nothing

**Answer: B.** The argument is an lvalue, so it is copied. A by-value parameter cannot be elided on return, so it is implicitly **moved** into `b`.

### Move semantics

**Q15.** A class declares only `~T() {}` plus a copy constructor. What does `T b = std::move(a);` call?

A) the generated move constructor · B) the copy constructor · C) compile error · D) nothing

**Answer: B.** A declared destructor or copy operation means no moves are generated, so `std::move` falls back to copying.

**Q16.** `const Buffer a(3); Buffer b = std::move(a);` Which constructor runs?

A) move · B) copy · C) compile error · D) none

**Answer: B.** `std::move(a)` is `const Buffer&&`, which cannot bind to `Buffer&&` but can bind to `const Buffer&`.

**Q17.** After `Buffer b = std::move(a);` with the course's move constructor, what is true?

A) `a` no longer exists · B) `a.m_data == nullptr`, `a` still exists, and its destructor runs safely later · C) `a` and `b` share the data · D) `a`'s destructor is skipped

**Answer: B.** Moving does not end `a`'s lifetime; `delete[] nullptr` is a no-op.

**Q18.** What does `std::move(x);` on its own line do?

A) moves `x` into a temporary · B) empties `x` · C) nothing: it is only a cast · D) calls the move constructor

**Answer: C.**

**Q19.** A class declares a move constructor and nothing else. What does `T b = a;` (where `a` is an lvalue) do?

A) copies · B) moves · C) compile error: the copy constructor is deleted · D) shallow copy

**Answer: C.** Declaring a move operation deletes both copy operations.

### Assignment

**Q20.** What goes wrong on `a = a;`?

```cpp
Buffer& Buffer::operator=(const Buffer& rhs) {
    delete[] m_data;
    m_size = rhs.m_size;
    m_data = new int[m_size];
    for (int i = 0; i < m_size; i++) m_data[i] = rhs.m_data[i];
    return *this;
}
```

A) nothing · B) a memory leak · C) it copies from memory that was just freed (UB) · D) compile error

**Answer: C.** `rhs` **is** `*this`, so `rhs.m_data` was deleted on the first line (Item 11).

**Q21.** `operator=` is declared `void operator=(const Buffer&)`. Which line no longer compiles?

A) `a = b;` · B) `a = b = c;` · C) `Buffer d = a;` · D) all of them

**Answer: B.** `b = c` returns `void`, which cannot be assigned to `a` (Item 10). C is the copy constructor, not affected.

**Q22.** `struct S { const int c; S(int x) : c(x) {} };` Which line fails?

A) `S a(1);` · B) `S b(a);` · C) `a = b;` · D) none

**Answer: C.** A `const` (or reference) member deletes the generated copy assignment. The copy constructor still exists (Item 5).

**Q23.** In `Derived`'s copy constructor `Derived(const Derived& o) : m_x(o.m_x) {}`, what happens to the `Base` part?

A) it is copied automatically · B) it is built with `Base`'s **default** constructor · C) compile error · D) it is left uninitialized

**Answer: B.** You must write `: Base(o), m_x(o.m_x)` (Item 12). If `Base` has no default constructor, this is a compile error instead.

### Inheritance and polymorphism

**Q24.** `class Base { public: ~Base(); };` `Base* p = new Derived; delete p;` What happens?

A) `~Derived` then `~Base` · B) undefined behaviour; typically only `~Base` runs · C) compile error · D) only `~Derived` runs

**Answer: B.** A polymorphic base needs a `virtual` destructor.

**Q25.** `speak()` is virtual. `void show(Animal a) { a.speak(); }` and `Dog d; show(d);` What is called?

A) `Dog::speak` · B) `Animal::speak` · C) compile error · D) UB

**Answer: B.** Passing by value **slices** the `Dog` into an `Animal`. With `Animal&`, `Dog::speak` would run.

**Q26.** `Base`'s constructor calls the virtual `init()`, which `Derived` overrides. `Derived d;` runs which `init()`?

A) `Derived::init` · B) `Base::init` · C) both · D) neither

**Answer: B.** During `Base`'s constructor, the object is still only a `Base`.

**Q27.** `class Shape { public: virtual double area() const = 0; };` Which line compiles?

A) `Shape s;` · B) `Shape* p = new Shape;` · C) `Shape* p = new Circle(2);` (Circle overrides `area`) · D) `std::vector<Shape> v(1);`

**Answer: C.** An abstract class cannot be instantiated, but pointers and references to it are fine.

**Q28.** `Base` has `void f(int)` and `void f(double)`. `Derived` declares only `void f(int)`. What does `Derived d; d.f(2.5);` call?

A) `Base::f(double)` · B) `Derived::f(int)`, with 2.5 converted to 2 · C) compile error · D) ambiguous

**Answer: B.** `Derived::f` **hides** every `Base::f`. Add `using Base::f;` to bring them back.

### Resources, smart pointers, const

**Q29.** What does `s1.use_count()` show at the two points?

```cpp
auto s1 = std::make_shared<int>(5);
{ auto s2 = s1; auto s3 = s2; /* (1) */ }
/* (2) */
```

A) 1 and 1 · B) 3 and 1 · C) 3 and 3 · D) 2 and 1

**Answer: B.** Each copy increments the count; `s2` and `s3` are destroyed at `}`.

**Q30.** `auto p1 = std::make_unique<int>(5);` Which line is a compile error?

A) `auto p2 = std::move(p1);` · B) `auto p2 = p1;` · C) `p1.reset();` · D) `if (p1) {}`

**Answer: B.** `unique_ptr` is move-only. After A, `p1` is null.

**Q31.** `int* p = new int[5]; delete p;` is:

A) fine · B) a leak of 4 ints · C) undefined behaviour · D) a compile error

**Answer: C.** `new[]` must be paired with `delete[]`.

**Q32.** A constructor allocates `m_a = new int[10];` then `m_b = new int[huge];` throws `bad_alloc`. What happens to `m_a`?

A) the destructor frees it · B) it **leaks**: the destructor of a partly built object never runs · C) it is freed automatically · D) the program always terminates

**Answer: B.** Make the members RAII types (`std::vector`, `unique_ptr`) and they are cleaned up.

**Q33.** In `void Buffer::print() const`, which line is a compile error? (`int* m_data; int m_size;`)

A) `std::cout << m_size;` · B) `m_data[0] = 7;` · C) `m_size = 0;` · D) none

**Answer: C.** In a `const` function the members are `const`. B compiles: the **pointer** is const, not the `int`s it points to.

**Q34.** `static int count;` and `static int get() { return m_size; }` inside `Buffer`. Problem?

A) none · B) a static function has no `this`, so it cannot use the non-static `m_size` · C) `count` must be `const` · D) static functions cannot return `int`

**Answer: B.**

### Exceptions and lambdas

**Q35.** What is printed?

```cpp
try { throw std::out_of_range("x"); }
catch (const std::exception&)    { std::cout << "E"; }
catch (const std::out_of_range&) { std::cout << "O"; }
```

A) `O` · B) `E` · C) `EO` · D) nothing

**Answer: B.** The first matching handler wins; the base-class handler is listed first.

**Q36.** `try { throw 5; } catch (double d) { }` What happens?

A) caught, `d == 5.0` · B) not caught: `std::terminate` · C) compile error · D) UB

**Answer: B.** Exception matching makes no arithmetic conversions.

**Q37.** What is printed?

```cpp
int x = 1;
auto f = [x]  { return x; };
auto g = [&x] { return x; };
x = 7;
std::cout << f() << g();
```

A) `11` · B) `17` · C) `77` · D) `71`

**Answer: B.** `[x]` copies 1 at creation; `[&x]` reads the current 7.

**Q38.** `int x = 0; auto f = [x]() { x++; };` What is the result?

A) `x` becomes 1 · B) compile error: the copy is read-only without `mutable` · C) the copy becomes 1 · D) UB

**Answer: B.** With `mutable`, the lambda's own copy changes and the outer `x` stays 0.
