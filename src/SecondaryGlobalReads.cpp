#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationExecution.hpp"
#include <math.h>
#pragma intrinsic(sqrt, atan2)

namespace
{
struct ScriptGlobals
{
    int integers[4];
    float reals[8];
};
__forceinline ScriptGlobals &Globals(SecondaryActorManagerView *actor)
{ return *reinterpret_cast<ScriptGlobals *>(actor->state.unknown124); }
__forceinline SecondaryActorManagerView *FirstActor()
{ return g_SecondaryMaster->Slot(0); }
__forceinline int &MasterInteger(unsigned int offset)
{ return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_SecondaryMaster) + offset); }
}

float __stdcall SecondaryMotionAngle(const CameraVector *position)
{
    const CameraVector *velocity = position + 1;
    __declspec(align(8)) float rounded = static_cast<float>(atan2(
        static_cast<double>(velocity->y), static_cast<double>(velocity->x)));
    return rounded;
}

float __stdcall SecondaryPositionDistance(const CameraVector *left, const CameraVector *right)
{
    __declspec(align(8)) float square = static_cast<float>(
        (left->x - right->x) * (left->x - right->x) +
        (left->y - right->y) * (left->y - right->y));
    __declspec(align(8)) float rounded = static_cast<float>(sqrt(static_cast<double>(square)));
    return rounded;
}

int SecondaryActorManagerView::ReadGlobalInt(int reference)
{
    switch (reference)
    {
    case -10000:
        return static_cast<int>(RandomNext32(&g_TextRandomState));
    case -9999:
        return static_cast<int>(AnimationRandomUnit(&g_TextRandomState));
    case -9987:
        return static_cast<int>(AnimationRandomSignedUnit(&g_TextRandomState));
    case -9997:
    case -9977:
        return static_cast<int>(state.world.position.x);
    case -9996:
    case -9976:
        return static_cast<int>(state.world.position.y);
    case -9995:
    case -9975:
        return static_cast<int>(state.local.position.x);
    case -9994:
    case -9974:
        return static_cast<int>(state.local.position.y);
    case -9993:
    case -9973:
        return static_cast<int>(state.offset.position.x);
    case -9992:
    case -9972:
        return static_cast<int>(state.offset.position.y);
    case -9991:
        return static_cast<int>(g_SecondaryActorReferences->position.x);
    case -9990:
        return static_cast<int>(g_SecondaryActorReferences->position.y);
    case -9988:
        return static_cast<int>(state.frame.current);
    case -9986:
        return static_cast<int>((state.flags >> 20) & 1u);
    case -9985:
        return static_cast<int>(Globals(this).integers[0]);
    case -9984:
        return static_cast<int>(Globals(this).integers[1]);
    case -9982:
        return static_cast<int>(Globals(this).integers[3]);
    case -9981:
        return static_cast<int>(Globals(this).reals[0]);
    case -9979:
        return static_cast<int>(Globals(this).reals[2]);
    case -9978:
        return static_cast<int>(Globals(this).reals[3]);
    case -9943:
        return static_cast<int>(Globals(FirstActor()).integers[0]);
    case -9942:
        return static_cast<int>(Globals(FirstActor()).integers[1]);
    case -9941:
        return static_cast<int>(Globals(FirstActor()).integers[2]);
    case -9983:
        return static_cast<int>(Globals(this).integers[2]);
    case -9940:
        return static_cast<int>(Globals(FirstActor()).integers[3]);
    case -9939:
        return static_cast<int>(Globals(FirstActor()).reals[0]);
    case -9938:
        return static_cast<int>(Globals(FirstActor()).reals[1]);
    case -9980:
        return static_cast<int>(Globals(this).reals[1]);
    case -9937:
        return static_cast<int>(Globals(FirstActor()).reals[2]);
    case -9936:
        return static_cast<int>(Globals(FirstActor()).reals[3]);
    case -9971:
        return static_cast<int>(state.local.angle);
    case -9970:
        return static_cast<int>(state.offset.angle);
    case -9958:
        return static_cast<int>(SecondaryMotionAngle(&state.world.position));
    case -9969:
        return static_cast<int>(state.local.speed);
    case -9968:
        return static_cast<int>(state.offset.speed);
    case -9967:
        return static_cast<int>(state.local.radius);
    case -9966:
        return static_cast<int>(state.offset.radius);
    case -9965:
        return static_cast<int>(g_SecondaryActorReferences->position.x);
    case -9964:
        return static_cast<int>(g_SecondaryActorReferences->position.y);
    case -9963:
        return static_cast<int>(FirstActor()->state.world.position.x);
    case -9962:
        return static_cast<int>(FirstActor()->state.world.position.y);
    case -9961:
        return static_cast<int>(static_cast<short>(ClearMissingAnimationId(&state.animationIds[0])->scriptId));
    case -9960:
        return static_cast<int>(g_SecondaryControllerGauge);
    case -9959:
        return static_cast<int>(g_SecondaryActorDifficulty);
    case -9954:
        return static_cast<int>(state.counter.value);
    case -9953:
        return static_cast<int>(g_SecondaryActorDifficulty == 0);
    case -9952:
        return static_cast<int>(g_SecondaryActorDifficulty == 1);
    case -9951:
        return static_cast<int>(g_SecondaryActorDifficulty == 2);
    case -9950:
        return static_cast<int>(g_SecondaryActorDifficulty == 3);
    case -9949:
        return static_cast<int>(MasterInteger(0x10));
    case -9948:
        return static_cast<int>(MasterInteger(0x14));
    case -9947:
        return static_cast<int>(g_SecondaryMaster->value018);
    case -9946:
        return g_SecondaryMaster->count;
    case -9945:
        return static_cast<int>(g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1);
    case -9944:
        return static_cast<int>(SecondaryPositionDistance(&state.world.position, &g_SecondaryActorReferences->position));
    case -9935:
        return static_cast<int>(Globals(this).reals[4]);
    case -9934:
        return static_cast<int>(Globals(this).reals[5]);
    case -9933:
        return static_cast<int>(Globals(this).reals[6]);
    case -9932:
        return static_cast<int>(Globals(this).reals[7]);
    case -9957:
        return static_cast<int>(1);
    default:
        return 0;
    }
}

float SecondaryActorManagerView::ReadGlobalFloat(int reference)
{
    switch (reference)
    {
    case -10000:
        return static_cast<float>(RandomNext32(&g_TextRandomState));
    case -9999:
        return static_cast<float>(AnimationRandomUnit(&g_TextRandomState));
    case -9987:
        return static_cast<float>(AnimationRandomSignedUnit(&g_TextRandomState));
    case -9998:
        return static_cast<float>(AnimationRandomSignedUnit(&g_TextRandomState) * 3.1415927410125732);
    case -9996:
    case -9976:
        return static_cast<float>(state.world.position.y);
    case -9995:
    case -9975:
        return static_cast<float>(state.local.position.x);
    case -9994:
    case -9974:
        return static_cast<float>(state.local.position.y);
    case -9993:
    case -9973:
        return static_cast<float>(state.offset.position.x);
    case -9992:
    case -9972:
        return static_cast<float>(state.offset.position.y);
    case -9991:
        return static_cast<float>(g_SecondaryActorReferences->position.x);
    case -9990:
        return static_cast<float>(g_SecondaryActorReferences->position.y);
    case -9989:
        return static_cast<float>(AngleToSecondaryPlayer(&state.world.position));
    case -9988:
        return static_cast<float>(state.frame.fraction);
    case -9986:
        return static_cast<float>((state.flags >> 20) & 1u);
    case -9984:
        return static_cast<float>(Globals(this).integers[1]);
    case -9983:
        return static_cast<float>(Globals(this).integers[2]);
    case -9981:
        return static_cast<float>(Globals(this).reals[0]);
    case -9980:
        return static_cast<float>(Globals(this).reals[1]);
    case -9978:
        return static_cast<float>(Globals(this).reals[3]);
    case -9935:
        return static_cast<float>(Globals(this).reals[4]);
    case -9934:
        return static_cast<float>(Globals(this).reals[5]);
    case -9933:
        return static_cast<float>(Globals(this).reals[6]);
    case -9932:
        return static_cast<float>(Globals(this).reals[7]);
    case -9943:
        return static_cast<float>(Globals(FirstActor()).integers[0]);
    case -9985:
        return static_cast<float>(Globals(this).integers[0]);
    case -9942:
        return static_cast<float>(Globals(FirstActor()).integers[1]);
    case -9941:
        return static_cast<float>(Globals(FirstActor()).integers[2]);
    case -9940:
        return static_cast<float>(Globals(FirstActor()).integers[3]);
    case -9982:
        return static_cast<float>(Globals(this).integers[3]);
    case -9939:
        return static_cast<float>(Globals(FirstActor()).reals[0]);
    case -9938:
        return static_cast<float>(Globals(FirstActor()).reals[1]);
    case -9937:
        return static_cast<float>(Globals(FirstActor()).reals[2]);
    case -9979:
        return static_cast<float>(Globals(this).reals[2]);
    case -9936:
        return static_cast<float>(Globals(FirstActor()).reals[3]);
    case -9971:
        return static_cast<float>(state.local.angle);
    case -9970:
        return static_cast<float>(state.offset.angle);
    case -9958:
        return static_cast<float>(SecondaryMotionAngle(&state.world.position));
    case -9969:
        return static_cast<float>(state.local.speed);
    case -9968:
        return static_cast<float>(state.offset.speed);
    case -9967:
        return static_cast<float>(state.local.radius);
    case -9966:
        return static_cast<float>(state.offset.radius);
    case -9965:
        return static_cast<float>(g_SecondaryActorReferences->position.x);
    case -9964:
        return static_cast<float>(g_SecondaryActorReferences->position.y);
    case -9963:
        return static_cast<float>(FirstActor()->state.world.position.x);
    case -9997:
    case -9977:
        return static_cast<float>(state.world.position.x);
    case -9962:
        return static_cast<float>(FirstActor()->state.world.position.y);
    case -9960:
        return static_cast<float>(g_SecondaryControllerGauge);
    case -9959:
        return static_cast<float>(g_SecondaryActorDifficulty);
    case -9957:
        return static_cast<float>(1);
    case -9956:
        return static_cast<float>(AngleToSecondaryPlayer(&state.local.position));
    case -9955:
        return static_cast<float>(AngleToSecondaryPlayer(&state.offset.position));
    case -9954:
        return static_cast<float>(state.counter.value);
    case -9953:
        return static_cast<float>(static_cast<float>(g_SecondaryActorDifficulty) == 0.0f);
    case -9952:
        return static_cast<float>(static_cast<float>(g_SecondaryActorDifficulty) == 1.0f);
    case -9951:
        return static_cast<float>(static_cast<float>(g_SecondaryActorDifficulty) == 2.0f);
    case -9950:
        return static_cast<float>(static_cast<float>(g_SecondaryActorDifficulty) == 3.0f);
    case -9949:
        return static_cast<float>(MasterInteger(0x10));
    case -9948:
        return static_cast<float>(MasterInteger(0x14));
    case -9947:
        return static_cast<float>(static_cast<int>(g_SecondaryMaster->value018));
    case -9946:
        return static_cast<float>(g_SecondaryMaster->count);
    case -9945:
        return static_cast<float>(g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1);
    case -9944:
        return static_cast<float>(SecondaryPositionDistance(&state.world.position, &g_SecondaryActorReferences->position));
    default:
        return 0.0f;
    }
}
