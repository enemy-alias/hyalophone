declare name "HYALOPHONE FX";
import("stdfaust.lib");

// Shared Zita reverb (same engine as dm.zita_light) with plugin controls.
mixAmt = hslider("Reverb Mix", 0.3, 0, 1, 0.001) : si.smoo;
decay  = hslider("Reverb Decay [unit:s]", 3.5, 0.5, 12, 0.01) : si.smoo;

process = _, _ <: (_, _), re.zita_rev1_stereo(20, 200, 6000, decay, decay*0.8, 96000)
        : ro.interleave(2, 2) : par(i, 2, (*(1.0 - mixAmt), *(mixAmt)) :> _);
