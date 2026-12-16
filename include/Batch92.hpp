#pragma once

/**
 * 第 92 批：Supervisor::swap_transform_matrices（0x0045B000，106B，/O2）。
 * 设置 D3D VIEW/PROJECTION 变换矩阵，并同步 AnmManager 的 2D 偏移。
 */

struct Float292 {
    float x;
    float y;
};

struct Camera92 {
    char unknown_0[0x60];
    char view_matrix[0x40];
    char projection_matrix[0x40];
    char unknown_1[0x1c];
    Float292 shake_offset;
};

struct ID3DDevice92 {
    virtual void __stdcall m0();
    virtual void __stdcall m1();
    virtual void __stdcall m2();
    virtual void __stdcall m3();
    virtual void __stdcall m4();
    virtual void __stdcall m5();
    virtual void __stdcall m6();
    virtual void __stdcall m7();
    virtual void __stdcall m8();
    virtual void __stdcall m9();
    virtual void __stdcall m10();
    virtual void __stdcall m11();
    virtual void __stdcall m12();
    virtual void __stdcall m13();
    virtual void __stdcall m14();
    virtual void __stdcall m15();
    virtual void __stdcall m16();
    virtual void __stdcall m17();
    virtual void __stdcall m18();
    virtual void __stdcall m19();
    virtual void __stdcall m20();
    virtual void __stdcall m21();
    virtual void __stdcall m22();
    virtual void __stdcall m23();
    virtual void __stdcall m24();
    virtual void __stdcall m25();
    virtual void __stdcall m26();
    virtual void __stdcall m27();
    virtual void __stdcall m28();
    virtual void __stdcall m29();
    virtual void __stdcall m30();
    virtual void __stdcall m31();
    virtual void __stdcall m32();
    virtual void __stdcall m33();
    virtual void __stdcall m34();
    virtual void __stdcall m35();
    virtual void __stdcall m36();
    virtual void __stdcall m37();
    virtual void __stdcall m38();
    virtual void __stdcall m39();
    virtual void __stdcall m40();
    virtual void __stdcall m41();
    virtual void __stdcall m42();
    virtual void __stdcall m43();
    virtual void __stdcall SetTransform(int state, void* matrix);
};

struct AnmManager92 {
    char unknown_0[0xd0];
    Float292 camera_2d_offset;
    void flush_sprites();
};

struct Supervisor92 {
    void swap_transform_matrices(Camera92* camera);
};

extern "C" AnmManager92* g_AnmManager92;
extern "C" ID3DDevice92* g_d3d_device92;
