#include "Chain.hpp"
#include "MainRuntime.hpp"

void __stdcall DrainRuntimeChain(ChainElement *head, ChainManagerView *manager)
{
    for (ChainNode *node = head->link.next; node;)
    {
        ChainElement *element = node->element;
        ChainNode *next = node->next;
        if (element)
        {
            if (g_MainRuntime.flags & 0x8000)
            {
                EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
                ++g_MainRuntime.criticalDepth[0];
            }
            UnregisterChainElement(manager, element);
            if (g_MainRuntime.flags & 0x8000)
            {
                LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
                --g_MainRuntime.criticalDepth[0];
            }
        }
        node = next;
    }
}
