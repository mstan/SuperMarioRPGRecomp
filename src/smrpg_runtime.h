#pragma once
#include <stdbool.h>
#include "common_cpu_infra.h"
const RtlGameInfo *SmrpgGameInfo(void);
void SmrpgDrawPpuFrame(void);
void SmrpgSetCustomRendererEnabled(bool enabled);
