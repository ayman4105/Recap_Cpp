# 07 — Memory Layout & Object Lifetime

Traditional process layout (simplified; exact sections and layout are implementation-dependent):

```text
Stack     automatic objects, call frames
Heap      dynamic allocations
.bss      zero-initialized static storage
.data     nonzero initialized static storage
.rodata   read-only constants
.text     machine instructions
```

```cpp
int a = 10;
int b;
static int c = 0;
const int d = 50;
void func() {
    int x = 20;
    static int y = 30;
    int* p = new int(40);
    delete p;
}
```

Typical placement: a/y .data; b/c .bss; d .rodata; x/p stack; allocated int heap. Optimizations may change or eliminate storage; not every const lives in .rodata.

## new/delete vs malloc/free
new creates objects and invokes constructors; delete destroys them and releases allocation. malloc allocates raw memory; free releases raw memory. Normal new throws std::bad_alloc on allocation failure; malloc returns null. Never mix allocation/deallocation families.

لو خرج p من scope من غير delete أو مالك آخر للـ allocated memory يحدث leak. RAII والـ smart pointers هنراجعهم Phase 02.
