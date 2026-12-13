#include "Chain.hpp"

ChainElement *__stdcall CreateOwnedChainElement(ChainCallback callback);
extern "C" ChainElement *__stdcall ChainElementCreationProbe(ChainCallback callback)
{
    return CreateOwnedChainElement(callback);
}
