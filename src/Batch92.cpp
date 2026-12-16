#include "Batch92.hpp"

// ===========================================================================
// 切换 VIEW/PROJECTION 矩阵（0x0045B000，106 字节，/O2）
// ===========================================================================
//@witness func=0x0045B000 kind=thiscall
void Supervisor92::swap_transform_matrices(Camera92* camera) {
    AnmManager92* anm = g_AnmManager92;
    if (anm != 0) anm->flush_sprites();
    g_d3d_device92->SetTransform(2, camera->view_matrix);
    g_d3d_device92->SetTransform(3, camera->projection_matrix);
    anm = g_AnmManager92;
    if (anm != 0) {
        anm->camera_2d_offset.x = camera->shake_offset.x;
        anm->camera_2d_offset.y = camera->shake_offset.y;
    }
}
