declare name "HYALOPHONE FX";
import("stdfaust.lib");

// Shared room on the summed voices: early reflections of a period space, then a Zita late field.
// Space 0 is the open Zita reverb the presets were made with; 1 to 4 are modelled rooms
// (size, surfaces and decay typical of the space; not measured impulse responses).
mixAmt  = hslider("Reverb Mix", 0.3, 0, 1, 0.001) : si.smoo;
// smoothing starts from 0 at load; a zero decay time divides by zero inside the reverb, so clamp it
decay   = hslider("Reverb Decay [unit:s]", 3.5, 0.5, 12, 0.01) : si.smoo : max(0.5);
space   = hslider("Space", 0, 0, 4, 1);
echoAmt = hslider("Echo", 0, 0, 1, 0.001) : si.smoo;
echoMs  = hslider("Echo Time [unit:ms]", 380, 40, 1500, 1) : si.smoo;

clockLvl  = hslider("Clockwork", 0, 0, 1, 0.001) : si.smoo;
clockRate = hslider("Tick Rate [unit:Hz]", 2, 0.5, 8, 0.01);
bellows   = hslider("Bellows", 0, 0, 1, 0.001) : si.smoo;
ambience  = hslider("Ambience", 0, 0, 1, 0.001) : si.smoo;
pedal     = hslider("Sustain Pedal", 0, 0, 1, 1);
pedalLvl  = hslider("Pedal Noise", 0, 0, 1, 0.001) : si.smoo;

// Tartini's third sound: square-law nonlinearity on the summed voices
thirdAmt = hslider("Third Sound", 0.3, 0, 1, 0.001) : si.smoo;
terzo(l, r) = l + t, r + t
with { m = 0.5*(l + r); t = m*m : fi.dcblocker : fi.lowpass(2, 1400.0) : *(6.0*thirdAmt); };

// per space: decay (s), high damping (Hz), early-reflection delays (ms) and gains
t60s  = (3.5, 0.9, 0.5, 2.6, 5.5);
damps = (6000.0, 5000.0, 3500.0, 7000.0, 4500.0);
ms1 = (7, 11, 17, 23, 31, 41);     g1 = (0.5, 0.4, 0.35, 0.3, 0.22, 0.15);    // music room
ms2 = (3, 5, 8, 12, 16, 21);       g2 = (0.5, 0.45, 0.4, 0.3, 0.25, 0.18);    // cabinet
ms3 = (13, 21, 29, 43, 57, 71);    g3 = (0.45, 0.38, 0.33, 0.28, 0.22, 0.18); // chapel
ms4 = (23, 37, 53, 71, 97, 127);   g4 = (0.4, 0.33, 0.3, 0.26, 0.2, 0.16);    // nave
spc    = int(space);
room   = max(1, spc) - 1;
pick(k, a, b, c, d) = ba.selectn(4, room, (ba.take(k + 1, a), ba.take(k + 1, b), ba.take(k + 1, c), ba.take(k + 1, d)));
tapMs(k) = pick(k, ms1, ms2, ms3, ms4);
tapG(k)  = pick(k, g1, g2, g3, g4);
er(x)  = sum(k, 6, x : de.delay(8192, int(tapMs(k)*0.001*ma.SR))*tapG(k)*(1.0 - 0.15*(k % 2)))*(spc > 0);
erR(x) = sum(k, 6, x : de.delay(8192, int(tapMs(k)*1.13*0.001*ma.SR))*tapG(k)*(0.85 + 0.15*(k % 2)))*(spc > 0);
t60    = select2(spc > 0, decay, ba.selectn(5, spc, t60s)*decay/3.5) : max(0.3);
damp   = ba.selectn(5, spc, damps);
late   = re.zita_rev1_stereo(20, 200, damp, t60*select2(spc == 3 | spc == 4, 1.0, 1.3), t60*0.8, 96000);
roomFx(l, r) = (l + er(l)*0.6, r + erR(r)*0.6) : late;

// Whispering-gallery echo: a darkening repeat, in time with nothing but the room
echo(l, r) = l + e, r + e
with { e = ((l + r)*0.5 : (+ : de.fdelay(96000, echoMs*0.001*ma.SR)) ~ (fi.lowpass(1, 2500.0) : *(0.38))) : *(echoAmt); };

// Mechanism: a clock escapement (tick and tock), the bellows' breath and the room's own noise,
// and the sustain pedal's thump down and felt swish up
mech = tick + breath + roomTone + pedalN
with {
  imp      = os.lf_imptrain(clockRate);

  tickTock = imp : fi.resonbp(3200.0, 18.0, 1.0)*0.6 + (imp : de.delay(48000, int(ma.SR*0.5/max(clockRate, 0.5))) : fi.resonbp(2300.0, 14.0, 1.0))*0.45;
  tick     = tickTock*clockLvl*2.0;
  breath   = no.pink_noise : fi.lowpass(2, 700.0) : *(bellows*0.3*(0.55 + 0.45*os.osc(0.22)));
  roomTone = no.pink_noise : fi.lowpass(1, 400.0) : *(ambience*0.06);
  pDown    = (pedal > pedal') : en.ar(0.001, 0.08);
  pUp      = (pedal < pedal') : en.ar(0.003, 0.15);
  pedalN   = (pDown*(os.osc(55.0)*0.8 + (no.noise : fi.lowpass(2, 600.0))*0.5) + pUp*(no.noise : fi.bandpass(1, 800.0, 3000.0))*0.3)*pedalLvl;
};

process = (terzo : echo : (_, _) <: (_, _), roomFx : ro.interleave(2, 2) : par(i, 2, (*(1.0 - mixAmt), *(mixAmt)) :> _)),
          (mech <: (_, _))
        : ro.interleave(2, 2) : (+, +);
