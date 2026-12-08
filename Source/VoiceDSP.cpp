#include "FaustBase.h"
#include "HyaloVoice.h"
FaustBase* createVoiceDSP() { return new HyaloVoice(); }
