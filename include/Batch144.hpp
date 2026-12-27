#pragma once

// Batch144：2 个新匹配函数（按类型分派写入）。

struct Helper144A {
    int __thiscall get();
};

struct Obj144A {
    char unknown_0[0x18];
    Helper144A h;
    void init();
    bool put1(int, int);
    bool put2(int, int);
    bool set(int v);
};

struct Helper144B {
    int __thiscall get();
};

struct Obj144B {
    char unknown_0[0x18];
    Helper144B h;
    void init();
    bool put1(int, int);
    bool put2(int, int);
    bool set(int v);
};

extern "C" int __cdecl sub_495b24_144(int, int, void*);
extern "C" int __cdecl sub_4a1248_144(int, int);
