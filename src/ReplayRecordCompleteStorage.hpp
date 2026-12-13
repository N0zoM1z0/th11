#pragma once
#include "TitleMenuRecord.hpp"

// Actual owning storage shared by the two replay factories. The derived
// constructor clears the complete record after constructing its stage links.
struct ReplayRecordCompleteStorage : TitleMenuRecordView
{
    ReplayRecordCompleteStorage() { memset(this, 0, sizeof(*this)); }
};

typedef char ReplayRecordCompleteSize[
    (sizeof(ReplayRecordCompleteStorage) == 0x2dc) ? 1 : -1];
