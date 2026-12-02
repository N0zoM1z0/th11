#pragma once
#include "StageResource.hpp"
#include <stddef.h>
#include <string.h>

struct AnimationDocumentView;

// laser.cpp. Class names come from the target's RTTI: LaserDataInf (vtable
// 0x494A0C, 20 slots) with derived LaserLineInf (0x494A64) and
// LaserInfiniteInf (0x494ABC). The manager allocation tag is "LaserInf".
// SecondaryClearObjectView and SecondaryHostObjectView are older partial
// views of the same objects.
//
// Slot names follow observed use: Initialize receives the spawn request right
// after allocation (0x424DF0), Update returning nonzero deletes the laser,
// Draw renders its two embedded VMs, Clear/ClearInRadius are the clearing
// entry points. The other slots keep their vtable offsets.
// StageTimerView's constructor clears the initialized bit; this adds the
// inline advance the laser update loop uses.
struct LaserTimer : StageTimerView
{
    // Inline form of AdvanceStageTimer (0x459270).
    __forceinline int Tick()
    {
        previous = current;
        if (*scale > static_cast<double>(0.99f) && *scale < 1.01f)
        {
            current++;
            fraction = static_cast<float>(fraction + 1.0);
        }
        else
        {
            fraction = *scale + fraction;
            current = static_cast<int>(fraction);
        }
        return current;
    }
};

// One of the eighteen per-command tween records: a timer and eight words
// whose meaning depends on the command (for example the duration at [5]).
union LaserPatternWord
{
    float f;
    int i;
};
struct LaserPatternRecord
{
    LaserTimer timer;
    LaserPatternWord words[8];
};

class LaserDataInf
{
public:
    LaserDataInf();
    void Unlink()
    {
        previous->next = next;
        if (next) next->previous = previous;
    }

    virtual void Unknown00();
    virtual int Initialize(void *request);
    virtual int Update();
    virtual int Draw();
    virtual int Unknown10();
    virtual int Clear(int mode, int flags);
    virtual int Unknown18(const CameraVector *, const CameraVector *, int, int);
    virtual int ClearInRadius(const CameraVector *position, float radius, int mode, int flags);
    virtual int Unknown20(int, int, int, int);
    virtual int Unknown24(int, int);
    virtual void Unknown28();
    virtual void Unknown2c();
    virtual void Unknown30();
    virtual void Unknown34();
    virtual void Unknown38();
    virtual void Unknown3c();
    virtual void Unknown40();
    virtual void Unknown44();
    virtual void Unknown48();
    virtual void Unknown4c();

    LaserDataInf *previous;
    LaserDataInf *next;
    int state;
    unsigned int unknown010;
    LaserTimer timer;
    LaserTimer timer028;
    CameraVector position;
    CameraVector velocity;
    float angle;
    float unknown058, unknown05c;
    float speed;
    float unknown064;
    unsigned char clearing;
    unsigned char started;
    unsigned char unknown06a[0x6c - 0x6a];
    int id;
    LaserPatternRecord patterns[18];
    unsigned int unknown418;
    unsigned int patternFlags;
    unsigned int unknown420;
    LaserTimer timer424;
    unsigned char unknown438[4];
    short spriteType, spriteColor;
};

// Per-kind parameter blocks; each is cleared by its own constructor before
// the embedded VMs are constructed.
struct LaserLineParams
{
    union
    {
        unsigned char unknown000[0x1e4];
        struct
        {
            CameraVector position;
            float angle, unknown010, value014, unknown018, value01c, speed;
            short spriteType, spriteColor;
            unsigned int flags;
            unsigned char commands[0x1b0];
            int spawnSound, commandSound;
        };
    };
    LaserLineParams() { memset(this, 0, sizeof(*this)); }
};

struct LaserInfiniteParams
{
    CameraVector position;
    CameraVector velocity;
    float angle, angularVelocity, lengthCap, initialLength, width, speed;
    int delayFrames, growFrames, activeFrames, fadeFrames, spawnSound, unknown044, id;
    short spriteType, spriteColor;
    unsigned int flags;
    unsigned char commands[0x1b0];
    LaserInfiniteParams()
    {
        memset(this, 0, sizeof(*this));
        speed = 8.0f;
    }
};

class LaserLineInf : public LaserDataInf
{
public:
    LaserLineInf();
    virtual void Unknown00();
    virtual int Initialize(void *request);
    virtual int Update();
    virtual int Draw();
    virtual int Unknown10();
    virtual void Unknown2c();
    virtual void Unknown34();
    virtual void Unknown40();

    LaserLineParams params;
    StageEmbeddedVm vm;
    StageEmbeddedVm vm2;
};

class LaserInfiniteInf : public LaserDataInf
{
public:
    LaserInfiniteInf();
    virtual int Initialize(void *request);
    virtual int Update();
    virtual int Draw();
    virtual int Unknown10();

    LaserInfiniteParams params;
    unsigned int unknown644;
    StageEmbeddedVm vm;
    StageEmbeddedVm vm2;
};

// The manager ("laser.cpp:115 LaserInf"). Its embedded LaserDataInf is the
// list head, so the first laser is head.next (+0x18).
class LaserInf
{
public:
    LaserInf();
    ~LaserInf();
    int Update();
    int Draw();
    // Out of line at 0x4248C0 (unreferenced); inlined in the spawn.
    void Append(LaserDataInf *laser)
    {
        LaserDataInf *last = tail;
        laser->previous = last;
        last->next = laser;
        count++;
        tail = laser;
    }
    // Out of line at 0x4248E0 (unreferenced); inlined where lasers are removed.
    void Remove(LaserDataInf *laser)
    {
        count--;
        laser->Unlink();
        if (tail == laser) tail = laser->previous;
    }

    unsigned char unknown000[0x08];
    ChainElement *updateElement;
    ChainElement *drawElement;
    LaserDataInf head;
    LaserDataInf *tail;
    int count;
    int nextId;
    CameraVector clearPosition;
    unsigned char unknown468[0x474 - 0x468];
    AnimationDocumentView *document;
    LaserDataInf *cursor;
};

// Same address as g_SecondaryClearManager (0x4A8E94), an older partial view.
extern LaserInf *g_LaserManager;

int __stdcall InitializeLaserManager(LaserInf *self);
LaserInf *__cdecl CreateLaserManager();
void __cdecl DeleteLaserManager();
int __fastcall LaserManagerUpdateCallback(LaserInf *self);
int __fastcall LaserManagerDrawCallback(LaserInf *self);
// 0x424DF0, the laser spawn, under its older ECL name: kind 0 is a line
// laser, kind 1 an infinite laser. Returns the new laser's ID.
int __stdcall CreateSecondaryHostObject(const void *packet, int kind);
// Called by ECL opcode 0x16D under this older name.
int __stdcall MarkSecondaryHostEffects();

typedef char LaserDataInfSize[(sizeof(LaserDataInf) == 0x440) ? 1 : -1];
typedef char LaserDataInfNext[(offsetof(LaserDataInf, next) == 8) ? 1 : -1];
typedef char LaserDataInfState[(offsetof(LaserDataInf, state) == 0xc) ? 1 : -1];
typedef char LaserDataInfClearing[(offsetof(LaserDataInf, clearing) == 0x68) ? 1 : -1];
typedef char LaserDataInfId[(offsetof(LaserDataInf, id) == 0x6c) ? 1 : -1];
typedef char LaserDataInfTimer[(offsetof(LaserDataInf, timer) == 0x14) ? 1 : -1];
typedef char LaserDataInfPosition[(offsetof(LaserDataInf, position) == 0x3c) ? 1 : -1];
typedef char LaserDataInfPatterns[(offsetof(LaserDataInf, patterns) == 0x70) ? 1 : -1];
typedef char LaserDataInfVelocity[(offsetof(LaserDataInf, velocity) == 0x48) ? 1 : -1];
typedef char LaserDataInfSpeed[(offsetof(LaserDataInf, speed) == 0x60) ? 1 : -1];
typedef char LaserDataInfPatternFlags[(offsetof(LaserDataInf, patternFlags) == 0x41c) ? 1 : -1];
typedef char LaserDataInfTimer424[(offsetof(LaserDataInf, timer424) == 0x424) ? 1 : -1];
typedef char LaserDataInfSpriteType[(offsetof(LaserDataInf, spriteType) == 0x43c) ? 1 : -1];
typedef char LaserLineParamsSize[(sizeof(LaserLineParams) == 0x1e4) ? 1 : -1];
typedef char LaserLineParamsSound[(offsetof(LaserLineParams, spawnSound) == 0x1dc) ? 1 : -1];
typedef char LaserLineSize[(sizeof(LaserLineInf) == 0xe8c) ? 1 : -1];
typedef char LaserLineVms[(offsetof(LaserLineInf, vm) == 0x624) ? 1 : -1];
typedef char LaserInfiniteSize[(sizeof(LaserInfiniteInf) == 0xeb0) ? 1 : -1];
typedef char LaserInfiniteParamsSize[(sizeof(LaserInfiniteParams) == 0x204) ? 1 : -1];
typedef char LaserInfiniteParamsSpeed[(offsetof(LaserInfiniteParams, speed) == 0x2c) ? 1 : -1];
typedef char LaserInfiniteParamsType[(offsetof(LaserInfiniteParams, spriteType) == 0x4c) ? 1 : -1];
typedef char LaserInfiniteVms[(offsetof(LaserInfiniteInf, vm) == 0x648) ? 1 : -1];
typedef char LaserInfSize[(sizeof(LaserInf) == 0x47c) ? 1 : -1];
typedef char LaserInfHead[(offsetof(LaserInf, head) == 0x10) ? 1 : -1];
typedef char LaserInfTail[(offsetof(LaserInf, tail) == 0x450) ? 1 : -1];
typedef char LaserInfClearPosition[(offsetof(LaserInf, clearPosition) == 0x45c) ? 1 : -1];
typedef char LaserInfDocument[(offsetof(LaserInf, document) == 0x474) ? 1 : -1];
typedef char LaserInfCursor[(offsetof(LaserInf, cursor) == 0x478) ? 1 : -1];
