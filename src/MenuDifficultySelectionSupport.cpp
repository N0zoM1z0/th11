#include "MenuDifficultySelection.hpp"
#include "MenuPrimary.hpp"

void MenuAnimationOwner::ExecuteEvent3(int script)
{
    SignalAndExecuteConfigurationAnimation(MenuAnimationId(this, script), 3);
}
