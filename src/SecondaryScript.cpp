#include "SecondaryScript.hpp"
#include "SecondaryScriptPolar.hpp"
#include <stdlib.h>
#include <string.h>

// Native 45B5B0 is RET-only; callers still evaluate and pass their arguments.
void __cdecl TraceSecondaryScript(...) {}
// Reviewed math boundaries; these implementations remain outside this TU.
float __stdcall SecondaryUnaryMathA(float value);
float __stdcall SecondaryUnaryMathB(float value);
float __stdcall SecondaryAngleMath(float y, float x);
float __stdcall AnimationDistanceRoot(float value);
float __stdcall NormalizeAngle(float value);

int SecondaryManager::ExecuteInstruction() { return 0; }
int SecondaryManager::ReadGlobalInt(int reference) { return 0; }
int *SecondaryManager::GlobalIntPointer(int reference) { return 0; }
float SecondaryManager::ReadGlobalFloat(int reference) { return 0.0f; }
float *SecondaryManager::GlobalFloatPointer(int reference) { return 0; }

SecondaryManager::~SecondaryManager()
{
    SecondaryThread *node = threads.next;
    while (node)
    {
        SecondaryThread *next = node->next;
        delete node->vm;
        delete node;
        node = next;
    }
}

namespace
{
__forceinline unsigned char *Payload(SecondaryInstruction *instruction)
{ return reinterpret_cast<unsigned char *>(instruction) + sizeof(*instruction); }
__forceinline SecondaryValue *Argument(SecondaryVm *self, int index)
{ return reinterpret_cast<SecondaryValue *>(Payload(self->instruction)) + index; }
// Pinned VC9/x86 lowers the variable count to the target hardware-masked CL shift.
__forceinline unsigned int ReferenceMask(int index) { return 1u << index; }
__forceinline int Add(int a, int b) { return static_cast<int>(static_cast<unsigned int>(a) + b); }
}

inline int __stdcall PopSecondaryValue(SecondaryStack *stack, char requested, void *output)
{
    if (stack->top - 4 < 0) return -1;
    stack->top = Add(stack->top, -4);
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<DWORD *>(stack->data + stack->top);
    if (requested)
    {
        stack->top = Add(stack->top, -4);
        char type = static_cast<char>(stack->data[stack->top]);
        if (type != 'f')
        {
            if (type == 'i' && requested == 'f') value->real = static_cast<float>(value->integer);
        }
        else if (requested == 'i') value->integer = static_cast<int>(value->real);
    }
    return 0;
}

namespace
{
__forceinline bool PopRaw(SecondaryStack *stack, void *output)
{ return ::PopSecondaryValue(stack, 0, output) == 0; }
__forceinline bool PopInt(SecondaryStack *stack, int *output)
{ return ::PopSecondaryValue(stack, 'i', output) == 0; }
__forceinline bool PopFloat(SecondaryStack *stack, float *output)
{ return ::PopSecondaryValue(stack, 'f', output) == 0; }
__forceinline int PopIntValue(SecondaryStack *stack, SecondaryValue *value)
{
    if (stack->top - 4 >= 0)
    {
        stack->top = Add(stack->top, -4);
        value->bits = *reinterpret_cast<DWORD *>(stack->data + stack->top);
        int result = value->integer;
        stack->top = Add(stack->top, -4);
        if (static_cast<char>(stack->data[stack->top]) == 'f') result = static_cast<int>(value->real);
        return result;
    }
    return value->integer;
}
__forceinline void PushRaw(SecondaryStack *stack, DWORD value)
{
    if (Add(stack->top, 4) < 4096)
    {
        *reinterpret_cast<DWORD *>(stack->data + stack->top) = value;
        stack->top = Add(stack->top, 4);
    }
}
__forceinline void PushInt(SecondaryStack *stack, int value)
{ PushSecondaryValue(stack, 'i', &value); }
__forceinline void PushFloat(SecondaryStack *stack, float value)
{ PushSecondaryValue(stack, 'f', &value); }
}

void *SecondaryStack::RelativeAddress(int offset)
{ return data + (frame + offset); }
void *__stdcall SecondaryStackAbsoluteAddress(SecondaryStack *self, int offset)
{ return self->data + offset; }
int __stdcall SecondaryStackTop(SecondaryStack *self) { return self->top; }
void SecondaryStack::SetTop(int offset) { top = offset; }
SecondaryProgramView *__stdcall SecondaryScriptTable(SecondaryManager *self) { return self->program; }

int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value)
{
    if (Add(self->top, 4) >= 4096) return -1;
    if (type)
    {
        self->data[self->top] = type;
        self->top = Add(self->top, 4);
    }
    memcpy(self->data + self->top, value, sizeof(DWORD));
    self->top = Add(self->top, 4);
    return 0;
}
int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes)
{
    int previous = self->top;
    int top = Add(previous, bytes);
    if (top >= 4096) return -1;
    self->top = top;
    PushRaw(self, self->frame);
    self->frame = previous;
    return 0;
}
int __stdcall EndSecondaryStackFrame(SecondaryStack *self)
{
    int previous = self->frame;
    if (self->top - 4 >= 0)
    {
        self->top = Add(self->top, -4);
        self->frame = *reinterpret_cast<int *>(self->data + self->top);
    }
    self->top = previous;
    return 0;
}
int __stdcall ReadSecondaryIntReference(SecondaryVm *self, int reference)
{
    if (reference >= 0)
    {
        SecondaryStack *stack = &self->stack;
        return *reinterpret_cast<int *>((stack->data + stack->frame) + reference);
    }
    if (reference == -1)
    {
        PopInt(&self->stack, &reference);
        return reference;
    }
    return self->owner->ReadGlobalInt(reference);
}
float __stdcall ReadSecondaryFloatReference(SecondaryVm *self, float reference)
{
    if (reference >= 0)
        return *reinterpret_cast<float *>(self->stack.data + self->stack.frame + static_cast<int>(reference));
    if (reference == -1.0f)
    {
        PopFloat(&self->stack, &reference);
        return reference;
    }
    return self->owner->ReadGlobalFloat(static_cast<int>(reference));
}
__declspec(noinline) int __stdcall ReadSecondaryIntArgument(SecondaryVm *self, int index)
{
    if (self->instruction->references & ReferenceMask(index))
    {
        int reference = Argument(self, index)->integer;
        if (reference >= 0)
            return *reinterpret_cast<int *>(self->stack.data + self->stack.frame + reference);
        if (reference == -1)
        {
            SecondaryStack *stack = &self->stack;
            int top = stack->top;
            if (top - 4 >= 0)
            {
                // The VM stores the value DWORD immediately above its type tag.
                top -= 4;
                stack->top = top;
                index = *reinterpret_cast<int *>(stack->data + top);
                top -= 4;
                stack->top = top;
                if (stack->data[top] == 'f')
                    index = static_cast<int>(*reinterpret_cast<float *>(&index));
            }
            return index;
        }
        return self->owner->ReadGlobalInt(reference);
    }
    return Argument(self, index)->integer;
}
__declspec(noinline) float __stdcall ReadSecondaryFloatArgument(SecondaryVm *self, int index)
{
    if (self->instruction->references & ReferenceMask(index))
    {
        // Compare the actual operand in place before converting its value.
        const float &reference = Argument(self, index)->real;
        if (reference >= 0.0f)
            return *reinterpret_cast<float *>(self->stack.data + self->stack.frame + static_cast<int>(reference));
        if (reference == -1.0f)
        {
            // A stack operand consumes a value already pushed by the script.
            float result;
            PopFloat(&self->stack, &result);
            return result;
        }
        return self->owner->ReadGlobalFloat(static_cast<int>(reference));
    }
    return Argument(self, index)->real;
}
int *__stdcall SecondaryIntDestination(SecondaryVm *self)
{
    if (self->instruction->references & 1)
    {
        const int &reference = Argument(self, 0)->integer;
        if (reference >= 0)
        {
            SecondaryStack *stack = &self->stack;
            return reinterpret_cast<int *>(stack->data + (stack->frame + reference));
        }
        return self->owner->GlobalIntPointer(reference);
    }
    return 0;
}
float *__stdcall SecondaryFloatDestination(SecondaryVm *self, int index)
{
    if (self->instruction->references & ReferenceMask(index))
    {
        // Compare the operand in place, then convert it to the frame offset.
        const float &reference = Argument(self, index)->real;
        if (reference >= 0.0f)
        {
            SecondaryStack *stack = &self->stack;
            int offset = static_cast<int>(reference);
            return reinterpret_cast<float *>(stack->data + (stack->frame + offset));
        }
        return self->owner->GlobalFloatPointer(static_cast<int>(reference));
    }
    return 0;
}
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self, const char *name)
{
    int low = 0, high = self->subroutineCount - 1;
    while (low <= high)
    {
        int middle = (high - low) / 2 + low;
        int order = strcmp(name, self->subroutines[middle].name);
        if (!order) return reinterpret_cast<SecondaryInstruction *>(self->subroutines[middle].body + 16);
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    return 0;
}
namespace
{
__forceinline int StartSubroutine(SecondaryManager *manager, const char *name)
{
    manager->current->instruction = FindSecondarySubroutine(manager->program, name);
    manager->current->time = 0;
    return manager->current->instruction ? 0 : -1;
}
__forceinline int ReferencedInt(SecondaryVm *vm, int index, int value)
{ return vm->instruction->references & ReferenceMask(index) ? ReadSecondaryIntReference(vm, value) : value; }
__forceinline float ReferencedFloat(SecondaryVm *vm, int index, float value)
{ return vm->instruction->references & ReferenceMask(index) ? ReadSecondaryFloatReference(vm, value) : value; }
}

int __stdcall EnterSecondaryScriptFrame(SecondaryVm *self, SecondaryVm *caller, int skip)
{
    unsigned int offset = Argument(caller, 0)->integer + 4 + skip * 4;
    DWORD savedFrame;
    memset(&savedFrame, 0, sizeof(savedFrame));
    int savedTop = self->stack.top;
    int destination = savedTop + 8;
    if (!savedTop)
    {
        PushRaw(&self->stack, savedFrame);
        destination = 12;
    }
    for (int i = skip + 1; i < caller->instruction->arguments; ++i, offset += 8, destination += 4)
    {
        char type = Payload(caller->instruction)[offset];
        if (type == 'f' || type == 'g')
        {
            float value = ReferencedFloat(caller, i, Argument(caller, (offset + 4) / 4)->real);
            if (Payload(caller->instruction)[offset + 1] == 'f') *reinterpret_cast<float *>(self->stack.data + destination) = value;
            else *reinterpret_cast<int *>(self->stack.data + destination) = static_cast<int>(value);
        }
        else
        {
            int value = ReferencedInt(caller, i, Argument(caller, (offset + 4) / 4)->integer);
            if (Payload(caller->instruction)[offset + 1] == 'f') *reinterpret_cast<float *>(self->stack.data + destination) = static_cast<float>(value);
            else *reinterpret_cast<int *>(self->stack.data + destination) = value;
        }
    }
    if (savedTop)
    {
        PopRaw(&self->stack, &savedFrame);
        self->stack.top = savedTop;
        *reinterpret_cast<DWORD *>(self->stack.data + savedTop - 4) = savedFrame;
        PushRaw(&self->stack, *reinterpret_cast<DWORD *>(&caller->time));
        PushRaw(&self->stack, reinterpret_cast<DWORD>(caller->instruction));
    }
    else
    {
        self->stack.top = 4;
        int zero; memset(&zero, 0, sizeof(zero));
        PushRaw(&self->stack, zero);
        PushRaw(&self->stack, zero);
    }
    SecondaryVm *previous = caller->owner->current;
    caller->owner->current = self;
    if (StartSubroutine(caller->owner, reinterpret_cast<const char *>(Payload(caller->instruction) + 4)))
    {
        TraceSecondaryScript(Payload(caller->instruction) + 4);
        caller->instruction = 0;
        return -1;
    }
    caller->owner->current = previous;
    return 0;
}
namespace
{
__forceinline void InsertAfter(SecondaryThread *list, SecondaryThread *node)
{
    if (list->next)
    {
        node->next = list->next;
        list->next->previous = node;
    }
    list->next = node;
    node->previous = list;
}
}

void __stdcall StartSecondaryThread(SecondaryManager *self, int id, int skip)
{
    SecondaryVm *vm = new SecondaryVm;
    SecondaryThread *node = new SecondaryThread;
    vm->time = 0;
    vm->id = id;
    vm->owner = self;
    vm->instruction = 0;
    vm->difficulty = self->current->difficulty;
    node->vm = vm;
    node->next = 0;
    node->previous = 0;
    InsertAfter(&self->threads, node);
    EnterSecondaryScriptFrame(vm, self->current, skip);
}
SecondaryThread *__stdcall FindSecondaryThread(SecondaryManager *self, int id)
{
    for (SecondaryThread *node = &self->threads; node; node = node->next)
        if (node->vm->id == id) return node;
    return 0;
}
void __stdcall StopSecondaryThreads(SecondaryManager *self)
{
    SecondaryThread *node = self->threads.next;
    while (node)
    {
        SecondaryThread *next = node->next;
        node->vm->instruction = 0;
        node = next;
    }
}
int __stdcall UpdateSecondaryScripts(SecondaryManager *self, float delta)
{
    int first = 1;
    for (SecondaryThread *node = &self->threads; node;)
    {
        SecondaryThread *next = node->next;
        self->current = node->vm;
        int result = RunSecondaryScript(self->current, delta);
        if (first)
        {
            if (result) return -1;
            first = 0;
        }
        else if (result)
        {
            delete self->current;
            if (node->next) node->next->previous = node->previous;
            if (node->previous) node->previous->next = node->next;
            node->next = 0;
            node->previous = 0;
            delete node;
        }
        node = next;
    }
    self->current = &self->main;
    return 0;
}

namespace
{

__forceinline void PopIntegerPair(SecondaryStack &stack, int &left, int &right)
{
    PopInt(&stack, &right);
    PopInt(&stack, &left);
}

// Each operation owns its operand temporaries, as in the native dispatch arms.
template<int Op> __forceinline void IntegerOperation(SecondaryStack *stack)
{
    int right;
    SecondaryValue operand;
    int left;
    if (Op > 58) PopIntegerPair(*stack, left, right);
    else
    {
        PopInt(stack, &right);
        if (Op >= 54) left = PopIntValue(stack, &operand);
        else PopInt(stack, &left);
    }
    // Native arithmetic pushes the updated left operand; predicates/bitwise
    // operations publish a distinct result object.
    if (Op <= 58)
    {
        if (Op == 50) left = Add(left, right);
        else if (Op == 52) left = static_cast<int>(static_cast<unsigned int>(left) - right);
        else if (Op == 54) left = static_cast<int>(static_cast<unsigned int>(left) * right);
        else if (Op == 56) left = left / right;
        else if (Op == 58) left = left % right;
        if (Op >= 54)
        {
            operand.integer = left;
            PushSecondaryValue(stack, 'i', &operand);
        }
        else PushSecondaryValue(stack, 'i', &left);
    }
    else
    {
        int result;
        if (Op == 59) result = left == right;
        else if (Op == 61) result = left != right;
        else if (Op == 63) result = left < right;
        else if (Op == 65) result = left <= right;
        else if (Op == 67) result = left > right;
        else if (Op == 69) result = left >= right;
        else if (Op == 73) result = left || right;
        else if (Op == 74) result = left && right;
        else if (Op == 75) result = left ^ right;
        else if (Op == 76) result = left | right;
        else result = left & right;
        PushSecondaryValue(stack, 'i', &result);
    }
}
__forceinline void PushNegatedFloatWord(SecondaryStack *stack, SecondaryValue &value, unsigned int bits)
{
    value.bits = 0u - bits;
    PushSecondaryValue(stack, 'f', &value);
}

template<int Op> __forceinline void FloatOperation(SecondaryStack *stack)
{
    float right, left;
    PopFloat(stack, &right);
    PopFloat(stack, &left);
    // Like the integer arithmetic, native pushes the updated left operand.
    if (Op <= 57)
    {
        if (Op == 51) left = left + right;
        else if (Op == 53) left = left - right;
        else if (Op == 55) left = left * right;
        else left = left / right;
        PushSecondaryValue(stack, 'f', &left);
    }
    else if (Op == 60) PushInt(stack, left == right);
    else if (Op == 62) PushInt(stack, left != right);
    else if (Op == 64) PushInt(stack, left < right);
    else if (Op == 66) PushInt(stack, left <= right);
    else if (Op == 68) PushInt(stack, left > right);
    else PushInt(stack, left >= right);
}
// Both referenced operand kinds return through these, so the value stays in a
// register across the conditional read.
__forceinline int TraceInteger(SecondaryVm *self, int argument, int value)
{
    if (self->instruction->references & ReferenceMask(argument))
        return ReadSecondaryIntReference(self, value);
    return value;
}
__forceinline float TraceReal(SecondaryVm *self, int argument, float value)
{
    if (self->instruction->references & ReferenceMask(argument))
        return ReadSecondaryFloatReference(self, value);
    return value;
}
// The native trace arm first separates the output format, then the stored value type.
template<bool RealOutput> __forceinline void TraceArgument(SecondaryVm *self,
    int &argument, int &typeOffset, int &valueWord)
{
    unsigned char *payload = Payload(self->instruction);
    int length = *reinterpret_cast<int *>(payload);
    // Native adds the type offset to the length before the instruction base.
    char type = reinterpret_cast<const char *>(self->instruction)[length + typeOffset + 0x14];
    if (type == 'f' || type == 'g')
    {
        float value = TraceReal(self, argument,
            reinterpret_cast<SecondaryValue *>(self->instruction)[length / 4 + valueWord].real);
        if (RealOutput) TraceSecondaryScript(static_cast<double>(value));
        else TraceSecondaryScript(static_cast<int>(value));
    }
    else
    {
        int value = TraceInteger(self, argument,
            reinterpret_cast<SecondaryValue *>(self->instruction)[length / 4 + valueWord].integer);
        if (RealOutput) TraceSecondaryScript(static_cast<double>(value));
        else TraceSecondaryScript(value);
    }
    typeOffset += 8;
    valueWord += 2;
    ++argument;
}
__forceinline void TraceInstruction(SecondaryVm *self)
{
    const char *cursor = reinterpret_cast<const char *>(Payload(self->instruction) + 4);
    char *scratch = static_cast<char *>(malloc(1024));
    scratch[0] = 0;
    TraceSecondaryScript();
    if (cursor)
    {
        int argument = 1, typeOffset = 0, valueWord = 6;
        const char *percent;
        do
        {
            percent = strchr(cursor, '%');
            if (!percent) { TraceSecondaryScript(); break; }
            strcpy(scratch, cursor);
            scratch[percent - cursor] = 0;
            TraceSecondaryScript();
            switch (percent[1])
            {
            case 'f':
                TraceArgument<true>(self, argument, typeOffset, valueWord);
                break;
            case 'd':
                TraceArgument<false>(self, argument, typeOffset, valueWord);
                break;
            case '%': TraceSecondaryScript(); break;
            }
            cursor = percent + 2;
        } while (percent && cursor);
    }
    TraceSecondaryScript();
    free(scratch);
}
}

int __stdcall RunSecondaryScript(SecondaryVm *self, float delta)
{
    if (!self->instruction) return -1;
    while (static_cast<double>(self->instruction->time) <= self->time)
    {
        SecondaryInstruction *instruction = self->instruction;
        int opcode = instruction->opcode;
        bool advance = true;
        if (self->difficulty & instruction->difficulty)
        {
            switch (opcode)
            {
            case 0: break;
            case 1: self->instruction = 0; return -1;
            case 10:
                EndSecondaryStackFrame(&self->stack);
                if (!self->stack.top) { self->instruction = 0; return -1; }
                PopRaw(&self->stack, &self->instruction);
                {
                    SecondaryStack &stack = self->stack;
                    if (stack.top - 4 >= 0)
                    {
                        stack.top = Add(stack.top, -4);
                        memcpy(&self->time, stack.data + stack.top, sizeof(self->time));
                    }
                }
                if (!self->instruction) return -1;
                break;
            case 15: StartSecondaryThread(self->owner, -1, 0); break;
            case 21: StopSecondaryThreads(self->owner); break;
            case 16:
            {
                unsigned int offset = Argument(self, 0)->bits + 4;
                int id = reinterpret_cast<int *>(Payload(self->instruction))[offset / 4];
                if (self->instruction->references & 2) id = ReadSecondaryIntReference(self, id);
                StartSecondaryThread(self->owner, id, 1);
                break;
            }
            case 17:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->instruction = 0;
                break;
            }
            case 18:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->flags |= 1;
                break;
            }
            case 19:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->flags &= ~1u;
                break;
            }
            case 20:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node)
                {
                    SecondaryVm *other = node->vm;
                    other->unknown1018 = ReadSecondaryIntArgument(self, 1);
                }
                break;
            }
            case 11:
                if (EnterSecondaryScriptFrame(self, self, 0)) return -1;
                advance = false;
                break;
            case 14:
            {
                int condition; PopInt(&self->stack, &condition);
                if (condition) goto Jump;
                break;
            }
            case 13:
            {
                int condition; PopInt(&self->stack, &condition);
                if (condition) break;
            }
            // Falls through: an unsatisfied case 13 and a satisfied case 14
            // share the unconditional jump.
            case 12:
            Jump:
                self->time = static_cast<float>(Argument(self, 1)->integer);
                self->instruction = reinterpret_cast<SecondaryInstruction *>(
                    reinterpret_cast<unsigned char *>(self->instruction) + Argument(self, 0)->bits);
                advance = false;
                break;
            case 83:
            {
                double previous = self->time;
                int amount = ReadSecondaryIntArgument(self, 0);
                self->time = static_cast<float>(previous - amount);
                break;
            }
            case 40: BeginSecondaryStackFrame(&self->stack, ReadSecondaryIntArgument(self, 0)); break;
            case 41: EndSecondaryStackFrame(&self->stack); break;
            case 42: PushInt(&self->stack, ReadSecondaryIntArgument(self, 0)); break;
            case 43: PopInt(&self->stack, SecondaryIntDestination(self)); break;
            case 44: PushFloat(&self->stack, ReadSecondaryFloatArgument(self, 0)); break;
            case 45: PopFloat(&self->stack, SecondaryFloatDestination(self, 0)); break;
            case 50: IntegerOperation<50>(&self->stack); break;
            case 52: IntegerOperation<52>(&self->stack); break;
            case 54: IntegerOperation<54>(&self->stack); break;
            case 56: IntegerOperation<56>(&self->stack); break;
            case 58: IntegerOperation<58>(&self->stack); break;
            case 51: FloatOperation<51>(&self->stack); break;
            case 53: FloatOperation<53>(&self->stack); break;
            case 55: FloatOperation<55>(&self->stack); break;
            case 57: FloatOperation<57>(&self->stack); break;
            case 59: IntegerOperation<59>(&self->stack); break;
            case 61: IntegerOperation<61>(&self->stack); break;
            case 63: IntegerOperation<63>(&self->stack); break;
            case 65: IntegerOperation<65>(&self->stack); break;
            case 67: IntegerOperation<67>(&self->stack); break;
            case 69: IntegerOperation<69>(&self->stack); break;
            case 71:
            {
                int value; PopInt(&self->stack, &value);
                PushInt(&self->stack, value == 0); break;
            }
            case 60: FloatOperation<60>(&self->stack); break;
            case 62: FloatOperation<62>(&self->stack); break;
            case 64: FloatOperation<64>(&self->stack); break;
            case 66: FloatOperation<66>(&self->stack); break;
            case 68: FloatOperation<68>(&self->stack); break;
            case 70: FloatOperation<70>(&self->stack); break;
            case 72:
            {
                float value; PopFloat(&self->stack, &value);
                PushInt(&self->stack, value == 0.0f); break;
            }
            case 73: IntegerOperation<73>(&self->stack); break;
            case 74: IntegerOperation<74>(&self->stack); break;
            case 75: IntegerOperation<75>(&self->stack); break;
            case 76: IntegerOperation<76>(&self->stack); break;
            case 77: IntegerOperation<77>(&self->stack); break;
            case 84:
            {
                SecondaryValue value;
                value.integer = static_cast<int>(0u -
                    static_cast<unsigned int>(PopIntValue(&self->stack, &value)));
                PushSecondaryValue(&self->stack, 'i', &value);
                break;
            }
            case 85:
            {
                SecondaryStack *stack = &self->stack;
                SecondaryValue value;
                if (PopRaw(stack, &value))
                {
                    const unsigned int bits = value.bits;
                    stack->top = Add(stack->top, -4);
                    const char type = static_cast<char>(stack->data[stack->top]);
                    if (type == 'f' || type != 'i')
                    {
                        PushNegatedFloatWord(stack, value, bits);
                        break;
                    }
                    value.real = static_cast<float>(value.integer);
                }
                PushNegatedFloatWord(stack, value, value.bits);
                break;
            }
            case 78:
            {
                int value = ReadSecondaryIntArgument(self, 0);
                int pushed = value;
                *SecondaryIntDestination(self) = Add(value, -1);
                PushSecondaryValue(&self->stack, 'i', &pushed);
                break;
            }
            case 79:
            {
                float value; PopFloat(&self->stack, &value);
                float result = SecondaryUnaryMathA(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 88:
            {
                float value; PopFloat(&self->stack, &value);
                float result = AnimationDistanceRoot(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 80:
            {
                float value; PopFloat(&self->stack, &value);
                float result = SecondaryUnaryMathB(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 81:
            {
                SecondaryScriptPolarVector vector;
                vector.SetPolar(NormalizeAngle(ReadSecondaryFloatArgument(self, 2)),
                    ReadSecondaryFloatArgument(self, 3));
                *SecondaryFloatDestination(self, 0) = vector.x;
                *SecondaryFloatDestination(self, 1) = vector.y;
                break;
            }
            case 86:
            {
                float x = ReadSecondaryFloatArgument(self, 1);
                float y = ReadSecondaryFloatArgument(self, 2);
                float *destination = SecondaryFloatDestination(self, 0);
                *destination = x * x + y * y;
                break;
            }
            case 82:
            {
                float result = NormalizeAngle(ReadSecondaryFloatArgument(self, 0));
                *SecondaryFloatDestination(self, 0) = result;
                break;
            }
            case 87:
            {
                double endX = ReadSecondaryFloatArgument(self, 2);
                double endY = ReadSecondaryFloatArgument(self, 3);
                *SecondaryFloatDestination(self, 0) = SecondaryAngleMath(
                    static_cast<float>(endY - ReadSecondaryFloatArgument(self, 1)),
                    static_cast<float>(endX - ReadSecondaryFloatArgument(self, 0)));
                break;
            }
            case 30: TraceInstruction(self); break;
            default:
            {
                SecondaryManager &owner = *self->owner;
                const int result = owner.ExecuteInstruction();
                if (result == -1) return 0;
                break;
            }
            }
        }
        if (advance)
            self->instruction = reinterpret_cast<SecondaryInstruction *>(
                reinterpret_cast<unsigned char *>(self->instruction) + self->instruction->bytes);
    }
    self->time += delta;
    return 0;
}
