// SPDX-License-Identifier: Apache-2.0
#ifdef GPVIEW_WITH_DYNAMICS
#include "hmpath.h"

using namespace std;

string gethomepath()
{
    const char* configured = getenv("GPVIEW_DYNAMICS_DATA_DIR");
    if (configured && *configured)
        return configured;
#ifdef GPVIEW_INSTALLED_DYNAMICS_DATA_DIR
    ifstream installed(string(GPVIEW_INSTALLED_DYNAMICS_DATA_DIR) + "/ping/usrnbf.par");
    if (installed)
        return GPVIEW_INSTALLED_DYNAMICS_DATA_DIR;
#endif
    // __FILE__ locates the bundled ping directory in a source-tree build.
    const string source_file = __FILE__;
    const string::size_type slash = source_file.find_last_of("/\\");
    return slash == string::npos ? "." : source_file.substr(0, slash);
}
#endif
