// Renders one held note through the generated voice and effect DSP and fails if the output is silent or not finite.
#include "HyaloVoice.h"
#include "HyaloFx.h"
#include <cstdio>
int main()
{
    HyaloVoice v; ZoneUI ui; v.buildUserInterface (&ui); v.init (48000);
    HyaloFx fx;   ZoneUI fu; fx.buildUserInterface (&fu); fx.init (48000);
    if (! ui.get ("freq") || ! ui.get ("gain") || ! ui.get ("gate")) { std::printf ("missing freq/gain/gate\n"); return 1; }
    *ui.get ("freq") = 261.63f; *ui.get ("gain") = 0.7f; *ui.get ("gate") = 1.0f;
    float L[256], R[256], OL[256], OR[256]; float* o[2] = { L, R }; float* fo[2] = { OL, OR };
    double peak = 0; int bad = 0;
    for (int b = 0; b < 48000 * 2 / 256; ++b)
    {
        v.compute (256, nullptr, o);
        fx.compute (256, o, fo);
        for (int i = 0; i < 256; ++i) { if (! std::isfinite (OL[i])) ++bad; else peak = std::max (peak, (double) std::fabs (OL[i])); }
    }
    std::printf ("render test: peak %.4f, non-finite %d\n", peak, bad);
    return (peak > 0.01 && bad == 0) ? 0 : 1;
}
