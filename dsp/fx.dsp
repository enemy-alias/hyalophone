declare name "HYALOPHONE FX";
import("stdfaust.lib");

// Shared Zita reverb (same engine as dm.zita_light) with plugin controls.
mixAmt = hslider("Reverb Mix", 0.3, 0, 1, 0.001) : si.smoo;
// smoothing starts from 0 at load; a zero decay time divides by zero inside the reverb, so clamp it
decay  = hslider("Reverb Decay [unit:s]", 3.5, 0.5, 12, 0.01) : si.smoo : max(0.5);

// Tartini's third sound: square-law nonlinearity on the summed voices
thirdAmt = hslider("Third Sound", 0.3, 0, 1, 0.001) : si.smoo;
terzo(l, r) = l + t, r + t
with { m = 0.5*(l + r); t = m*m : fi.dcblocker : fi.lowpass(2, 1400.0) : *(6.0*thirdAmt); };

process = terzo <: (_, _), re.zita_rev1_stereo(20, 200, 6000, decay, decay*0.8, 96000)
        : ro.interleave(2, 2) : par(i, 2, (*(1.0 - mixAmt), *(mixAmt)) :> _);
