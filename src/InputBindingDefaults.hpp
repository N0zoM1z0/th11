#pragma once

__forceinline void SetDefaultInputBindings(short *bindings)
{
    bindings[0] = 0;
    bindings[1] = 1;
    bindings[2] = 2;
    bindings[8] = 3;
    bindings[3] = 4;
    bindings[4] = -1;
    bindings[5] = -1;
    bindings[6] = -1;
    bindings[7] = -1;
}
