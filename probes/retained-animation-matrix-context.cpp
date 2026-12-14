#include "AnimationVm.hpp"
void __stdcall InitializeRetainedAnimationMatrix(D3DMATRIX *);
extern "C" void __stdcall RetainedAnimationMatrixProbe(D3DMATRIX *matrix)
{
    InitializeRetainedAnimationMatrix(matrix);
}
