#include "AnimationVm.hpp"

// Independently retained identity-matrix initialization, using the same
// chained assignments as the inlined VM reset.
void __stdcall InitializeRetainedAnimationMatrix(D3DMATRIX *matrix)
{
    matrix->_12 = matrix->_13 = matrix->_14 = matrix->_21 =
    matrix->_23 = matrix->_24 = matrix->_31 = matrix->_32 =
    matrix->_34 = matrix->_41 = matrix->_42 = matrix->_43 = 0.0f;
    matrix->_11 = matrix->_22 = matrix->_33 = matrix->_44 = 1.0f;
}
