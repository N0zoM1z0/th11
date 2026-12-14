float *__stdcall SetRetainedNormalizedAngle(float *, float);
float *__stdcall SubtractRetainedNormalizedAngle(float *, float);
float *__stdcall AddRetainedNormalizedAngle(float *, float);
float *__stdcall SetRetainedNormalizedAngleCopy(float *, float);
extern "C" float *__stdcall RetainedAngleOperationsProbe(float *value, float angle, int operation)
{
    switch (operation)
    {
    case 0: return SetRetainedNormalizedAngle(value, angle);
    case 1: return SubtractRetainedNormalizedAngle(value, angle);
    case 2: return AddRetainedNormalizedAngle(value, angle);
    case 3: return SetRetainedNormalizedAngleCopy(value, angle);
    }
    return value;
}
