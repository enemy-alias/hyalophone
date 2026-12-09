declare name "HYALOPHONE FX";
import("stdfaust.lib");

//============================================================================
// Shared stage on the summed voices: third sound, echo, room, the action's background, output trim.
// Rooms and echoes are modelled on the named places (size, surfaces, documented decay and echo
// behaviour); they are not measured impulse responses.
//============================================================================
mixAmt   = hslider("Reverb Mix", 0.3, 0, 1, 0.001) : si.smoo;
// smoothing starts from 0 at load; a zero decay time divides by zero inside the reverb, so clamp it
decay    = hslider("Reverb Decay [unit:s]", 3.5, 0.5, 12, 0.01) : si.smoo : max(0.5);
space    = hslider("Space", 0, 0, 5, 1);
echoType = hslider("Echo Type", 0, 0, 3, 1);
echoAmt  = hslider("Echo", 0, 0, 1, 0.001) : si.smoo;
echoMs   = hslider("Echo Time [unit:ms]", 380, 40, 1500, 1) : si.smoo : max(40);
roomTone = hslider("Room Tone", 0, 0, 1, 0.001) : si.smoo;
actType  = hslider("Action", 0, 0, 4, 1);
bgLvl    = hslider("Background", 0, 0, 1, 0.001) : si.smoo;
pedal    = hslider("Sustain Pedal", 0, 0, 1, 1);
pedalLvl = hslider("Pedal Noise", 0, 0, 1, 0.001) : si.smoo;
trimDb   = hslider("Output Trim [unit:dB]", 0, -24, 18, 0.1) : si.smoo;

// Tartini's third sound: square-law nonlinearity on the summed voices
thirdAmt = hslider("Third Sound", 0.3, 0, 1, 0.001) : si.smoo;
terzo(l, r) = l + t, r + t
with { m = 0.5*(l + r); t = m*m : fi.dcblocker : fi.lowpass(2, 1400.0) : *(6.0*thirdAmt); };

//----------------------------------------------------------------------------
// Spaces. 0 open: the Zita field the first presets were made with (Decay in seconds).
// 1 Holywell Music Room, Oxford (1748)   2 Kunstkammer, Schloss Ambras (1570s)
// 3 Galerie des Glaces, Versailles (1684) 4 Thomaskirche, Leipzig   5 St Paul's Cathedral, London (1710)
// For 1-5 Decay scales the room's own decay (3.5 s = as modelled).
t60s  = (3.5, 1.4, 0.7, 2.2, 3.0, 7.0);
damps = (6000.0, 5000.0, 3500.0, 8500.0, 5500.0, 4000.0);
toneF = (400.0, 500.0, 900.0, 700.0, 300.0, 200.0);
ms1 = (6, 9, 14, 19, 27, 36);       g1 = (0.5, 0.42, 0.36, 0.3, 0.22, 0.16);
ms2 = (3, 5, 8, 11, 15, 20);        g2 = (0.55, 0.48, 0.4, 0.32, 0.26, 0.2);
ms3 = (11, 22, 33, 44, 55, 66);     g3 = (0.5, 0.45, 0.4, 0.35, 0.3, 0.26);   // parallel mirror walls: flutter
ms4 = (15, 24, 33, 47, 61, 78);     g4 = (0.45, 0.38, 0.33, 0.28, 0.22, 0.18);
ms5 = (25, 41, 58, 79, 104, 135);   g5 = (0.4, 0.34, 0.3, 0.26, 0.21, 0.17);
spc  = int(space);
room = max(1, spc) - 1;
pick(k, a, b, c, d, e) = ba.selectn(5, room, (ba.take(k + 1, a), ba.take(k + 1, b), ba.take(k + 1, c), ba.take(k + 1, d), ba.take(k + 1, e)));
tapMs(k) = pick(k, ms1, ms2, ms3, ms4, ms5);
tapG(k)  = pick(k, g1, g2, g3, g4, g5);
er(x)  = sum(k, 6, x : de.delay(8192, int(tapMs(k)*0.001*ma.SR))*tapG(k)*(1.0 - 0.15*(k % 2)))*(spc > 0);
erR(x) = sum(k, 6, x : de.delay(8192, int(tapMs(k)*1.13*0.001*ma.SR))*tapG(k)*(0.85 + 0.15*(k % 2)))*(spc > 0);
t60  = select2(spc > 0, decay, ba.selectn(6, spc, t60s)*decay/3.5) : max(0.3);
damp = ba.selectn(6, spc, damps);
late = re.zita_rev1_stereo(20, 200, damp, t60*select2(spc >= 4, 1.0, 1.3), t60*0.8, 96000);
roomFx(l, r) = (l + er(l)*0.6, r + erR(r)*0.6) : late;
tone = no.pink_noise : fi.lowpass(2, ba.selectn(6, spc, toneF)) : *(0.05*roomTone);

//----------------------------------------------------------------------------
// Echoes. 0 plain repeat at Echo Time.
// 1 Whispering Gallery, St Paul's: sound creeping round the dome wall, smeared and darkening.
// 2 Villa Simonetta, Milan: the multiple echo between its wings that Kircher described; many quick repeats.
// 3 Gol Gumbaz, Bijapur (1656): a few long, dark repeats under the dome.
// For 1-3 Echo Time scales the place (380 ms = as modelled).
eT    = ba.selectn(4, int(echoType), (1.0, 0.31, 0.17, 0.26));
eFb   = ba.selectn(4, int(echoType), (0.38, 0.62, 0.86, 0.66));
eLp   = ba.selectn(4, int(echoType), (2500.0, 1800.0, 4000.0, 1200.0));
delayS = select2(echoType > 0.5, echoMs*0.001, eT*echoMs/380.0) : min(1.9);
diffuse(x) = select2(int(echoType) == 1, x, x : fi.allpass_comb(1024, 377, -0.6) : fi.allpass_comb(1024, 241, -0.6));
echo(l, r) = l + e, r + e
with { e = ((l + r)*0.5 : (+ : de.fdelay(96000, delayS*ma.SR)) ~ (fi.lowpass(1, eLp) : diffuse : *(eFb))) : *(echoAmt); };

//----------------------------------------------------------------------------
// The action's background, one per mechanism, at random rather than in time:
// 0 Ruckers harpsichord: the case settling, a creak now and then
// 1 Silbermann organ: wind from the bellows and the wind trunk
// 2 Swiss cylinder movement: the governor's fan and the cylinder's gears
// 3 Franklin armonica: the treadle's creak and the spindle turning
// 4 Componium: the spring motor and the gear train
rare(rate, i) = (no.noises(8, i) : abs) > (1.0 - 2.0*rate/ma.SR);
knock(trig, f, t) = trig : fi.tf2(1.0, 0.0 - r*cos(w), 0.0, -2.0*r*cos(w), r*r)
with { w = 2.0*ma.PI*f/ma.SR; r = exp(-6.91/(t*ma.SR)); };
caseBg   = knock(rare(0.4, 0), 330.0, 0.08)*0.3 + knock(rare(0.25, 1), 180.0, 0.12)*0.25;
windBg   = no.pink_noise : fi.lowpass(2, 650.0) : *(0.3*(0.6 + 0.4*os.osc(0.19))) : +(no.noise : fi.lowpass(1, 90.0) : *(0.2));
fanBg    = (no.noise : fi.bandpass(2, 900.0, 2200.0)) * (0.5 + 0.5*os.osc(28.0)) * 0.1 + knock(rare(14.0, 2), 4200.0, 0.006)*0.08;
treadle  = os.lf_imptrain(0.9) : en.ar(0.05, 0.25) : *(no.noise : fi.resonbp(1400.0, 8.0, 1.0)) : *(0.15);
spindle  = no.noise : fi.lowpass(2, 120.0) : *(0.2*(0.8 + 0.2*os.osc(1.8)));
treadBg  = treadle + spindle;
gearBg   = knock(rare(22.0, 3), 3100.0, 0.008)*0.08 + knock(rare(6.0, 4), 1700.0, 0.015)*0.1 + (no.noise : fi.lowpass(1, 300.0) : *(0.04));
background = ba.selectn(5, int(actType), caseBg, windBg, fanBg, treadBg, gearBg) : *(bgLvl);

pedalN = (pDown*(os.osc(55.0)*0.8 + (no.noise : fi.lowpass(2, 600.0))*0.5) + pUp*(no.noise : fi.bandpass(1, 800.0, 3000.0))*0.3)*pedalLvl
with { pDown = (pedal > pedal') : en.ar(0.001, 0.08); pUp = (pedal < pedal') : en.ar(0.003, 0.15); };

// Janissary stop: bass drum, cymbal, triangle. The plugin steps the three hit counters on each key.
janLvl  = hslider("Janissary", 0, 0, 1, 0.001) : si.smoo;
changed = _ <: (_ != _');
drumT   = hslider("Drum Hit", 0, 0, 1000, 1) : changed;
cymT    = hslider("Cymbal Hit", 0, 0, 1000, 1) : changed;
triT    = hslider("Triangle Hit", 0, 0, 1000, 1) : changed;
drum    = drumT : en.ar(0.001, 0.35) : *(os.osc(52.0 + 45.0*(drumT : en.ar(0.0005, 0.04)))) : +(drumT : en.ar(0.001, 0.05) : *(no.noise : fi.lowpass(2, 400.0)) : *(0.6));
cymF(i) = ba.take(i + 1, (523, 1271, 2213, 3407, 4381, 5869, 7127));
cymbal  = sum(i, 7, knock(cymT, cymF(i), 0.9 - 0.1*i)) * 0.12 + (cymT : en.ar(0.001, 0.5) : *(no.noise : fi.bandpass(2, 3000.0, 9000.0)) : *(0.25));
triF(i) = ba.take(i + 1, (1253, 3391, 5604, 8210));
triangle = sum(i, 4, knock(triT, triF(i), 1.6 - 0.3*i)) * 0.1;
hitVel  = hslider("Hit Velocity", 1, 0, 1, 0.001) : si.smooth(0.9);
// the Panharmonicon's cannon, for Wellington's Victory: a deep charge and the roll of its report
canT    = hslider("Cannon Hit", 0, 0, 1000, 1) : changed;
cannon  = canT : en.ar(0.003, 2.2) : *(os.osc(34.0 + 40.0*(canT : en.ar(0.001, 0.12)))) : +(canT : en.ar(0.002, 0.9) : *(no.noise : fi.lowpass(3, 260.0)) : *(0.9));
janissaryN = (drum*0.9 + cymbal + triangle + cannon*1.2) : *(0.35*janLvl*hitVel);

noises = background + pedalN + janissaryN;

//----------------------------------------------------------------------------
// Sand: grains of the instrument's own sound, the way sand gathers on Chladni's plates. Eight grain
// readers take windowed pieces from the last 1.5 s at scattered points and transposed; Freeze stops
// new sound coming in and keeps cycling what is there.
sandAmt  = hslider("Sand", 0, 0, 1, 0.001) : si.smoo;
grainMs  = hslider("Grain Size [unit:ms]", 80, 10, 400, 0.1);
density  = hslider("Grain Density", 12, 1, 80, 0.01);
scatter  = hslider("Scatter", 0.5, 0, 1, 0.001);
gPitch   = hslider("Grain Pitch", 0, 0, 12, 0.01);
freeze   = hslider("Freeze", 0, 0, 1, 1) : si.smoo;
loopN    = int(1.5*ma.SR);
sandBuf  = (_*freeze + _*(1.0 - freeze)) ~ de.delay(262144, loopN - 1);   // first input is the loop, second the new sound
grain(k, b) = b : de.fdelay(262144, dly) : *(win)
with {
  rate = density/8.0;
  ph   = ma.frac(os.lf_sawpos(rate) + k/8.0);
  trig = ph < ph';
  rp   = no.noises(16, k) : ba.sAndH(trig);
  rq   = no.noises(16, k + 8) : ba.sAndH(trig);
  gf   = min(1.0, grainMs*0.001*rate);
  u    = min(1.0, ph/gf);
  win  = (0.5 - 0.5*cos(2.0*ma.PI*u))*(ph < gf);
  ratio = pow(2.0, gPitch*rq/12.0);
  gl   = grainMs*0.001*ma.SR;
  dly  = clip(2.0, loopN - 2.0, 0.01*ma.SR + (0.5 + 0.5*rp)*scatter*(loopN - gl - 0.02*ma.SR) + (1.0 - ratio)*u*gl + max(0.0, (ratio - 1.0))*gl);
};
clip(lo, hi, x) = max(lo, min(hi, x));
sand(l, r) = l + sandAmt*gl, r + sandAmt*gr
with {
  b  = (l + r)*0.5 : sandBuf;
  gs = b <: par(k, 8, grain(k));
  gl = gs : (_, !, _, !, _, !, _, !) :> *(0.7);
  gr = gs : (!, _, !, _, !, _, !, _) :> *(0.7);
};
trim = ba.db2linear(trimDb);

process = (terzo, (noises <: (_, _))) :> (_, _) : sand : echo
        <: (_, _), roomFx : ro.interleave(2, 2) : par(i, 2, (*(1.0 - mixAmt), *(mixAmt)) :> _)
        : (_, _), (tone <: (_, _)) :> (_, _)
        : par(i, 2, *(trim));
