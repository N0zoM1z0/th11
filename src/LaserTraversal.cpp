#include "LaserTraversal.hpp"

LaserDataInf *__cdecl BeginLaserIteration()
{
    LaserInf *manager = g_LaserManager;
    manager->cursor = manager->head.next;
    return manager->cursor;
}

LaserDataInf *__cdecl NextLaserIteration()
{
    LaserInf *manager = g_LaserManager;
    LaserDataInf *current = manager->cursor;
    if (current)
    {
        manager->cursor = current->next;
        return manager->cursor;
    }
    return 0;
}
