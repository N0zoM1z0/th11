#include "SecondaryStageProgress.hpp"
void SecondaryStageProgressView::SetProgress(int next)
{
    if (progress != next)
    {
        progress = next;
        dialogueProgressCounter = 0;
    }
    else progress = next;
}
