#include "main/system/controller_init.h"
#include "Dolphin/pad.h"
#include "Dolphin/OS/OSSerial.h"

void initInputDevices(void) {
    PADInit();
    SISetSamplingRate(0);
}
