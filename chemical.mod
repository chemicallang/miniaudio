module miniaudio

source "src"

import std

link c "upstream/miniaudio.c"
link c "shim/chem_miniaudio.c"
