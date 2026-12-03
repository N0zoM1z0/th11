unsigned int __stdcall PublishInputForSlot(unsigned int slot, unsigned int buttons);

extern "C" unsigned int __stdcall PublishInputForSlotProbe(unsigned int slot, unsigned int buttons)
{
    return PublishInputForSlot(slot, buttons);
}
