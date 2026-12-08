#include "HyaloVoice.h"
#include "HyaloFx.h"
#include <cstdio>
int main()
{
    HyaloVoice v; ZoneUI ui; v.buildUserInterface (&ui); v.init (48000);
    HyaloFx fx;   ZoneUI fu; fx.buildUserInterface (&fu); fx.init (48000);
    *ui.get ("freq") = 261.63f; *ui.get ("gain") = 0.7f; *ui.get ("gate") = 1.0f;
    float L[256], R[256], OL[256], OR[256]; float* o[2] = { L, R }; float* fo[2] = { OL, OR };
    long firstV = -1, firstF = -1; double pv = 0, pf = 0;
    for (int b = 0; b < 48000 * 2 / 256; ++b)
    {
        v.compute (256, nullptr, o);
        for (int i = 0; i < 256; ++i) { if (! std::isfinite (L[i]) && firstV < 0) firstV = b * 256 + i; if (std::isfinite (L[i])) pv = std::max (pv, (double) std::fabs (L[i])); }
        for (int i = 0; i < 256; ++i) if (! std::isfinite (L[i])) L[i] = R[i] = 0;
        fx.compute (256, o, fo);
        for (int i = 0; i < 256; ++i) { if (! std::isfinite (OL[i]) && firstF < 0) firstF = b * 256 + i; if (std::isfinite (OL[i])) pf = std::max (pf, (double) std::fabs (OL[i])); }
    }
    std::printf ("voice: peak %.4f first-bad %ld | fx: peak %.4f first-bad %ld\n", pv, firstV, pf, firstF);
    return 0;
}
