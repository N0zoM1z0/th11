#include "Chain.hpp"
#include <new>
namespace {
struct OwnedChainElement : ChainElement
{
    OwnedChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
}
ChainElement *__stdcall CreateOwnedChainElement(ChainCallback callback)
{
    ChainElement *element = new OwnedChainElement;
    element->flags |= 1;
    element->SetCallback(callback);
    return element;
}
