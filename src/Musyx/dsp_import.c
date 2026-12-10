#include "musyx/dsp_import.h"

/* The MusyX DSP microcode, uploaded by salInitDsp (hw_dolphin.c). Its bytes are
 * extracted from the game at build time (config.yml `extract`) into
 * build/<version>/include/musyx/dspSlave.inc. */
char dspSlave[] ATTRIBUTE_ALIGN(32) = {
#include "musyx/dspSlave.inc"
};

u16 dspSlaveLength = sizeof(dspSlave);
