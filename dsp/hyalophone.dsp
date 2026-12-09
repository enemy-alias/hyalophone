declare name "HYALOPHONE";
declare version "1.0";
declare description "6-voice stick-slip friction / air-reed physical model: crystal glass, mercury membrane, metal spring, panharmonicon reed";
declare options "[midi:on][nvoices:6]";

import("stdfaust.lib");

//============================================================================
// POLYPHONIC VOICE PARAMETERS (driven by the poly engine / MIDI keyboard)
//============================================================================
freq = hslider("freq", 440, 20, 20000, 0.01);
gain = hslider("gain", 0.5, 0, 1, 0.01);
gate = button("gate");

//============================================================================
// UI
//============================================================================
top(x)  = hgroup("HYALOPHONE", x);
excG(x) = top(vgroup("[0]Friction Exciter", x));
matG(x) = top(vgroup("[1]Material Matrix", x));
clkG(x) = top(vgroup("[2]Componium Engine", x));
resG(x) = top(vgroup("[3]Resonance", x));
envG(x) = top(vgroup("[4]Envelope", x));

// Pressure: dedicated slider, also on CC2 (breath controller).
// Faust Web IDE MIDI handling parses ctrl/key/keyon/keyoff/pitchwheel only,
// so channel aftertouch cannot be bound here; route aftertouch -> CC2 in your
// MIDI host if your keyboard only sends pressure.
pressRaw = excG(hslider("[0]Pressure [midi:ctrl 2]", 0.65, 0, 1, 0.001));
moistRaw = excG(hslider("[1]Moisture-Slip [midi:ctrl 1]", 0.25, 0, 1, 0.001));
grit     = excG(hslider("[2]Friction Grit-Slip", 0.5, 0, 1, 0.001)) : si.smoo;
bowSpeed = excG(hslider("[3]Bow Speed", 0.5, 0, 1, 0.001)) : si.smoo;

morphUI  = matG(hslider("[0]Material Morph [tooltip:0 Glass, 1 Mercury, 2 Spring, 3 Reed]", 0, 0, 3, 0.001)) : lag(0.06);
thick    = matG(hslider("[1]Glass Thickness", 0.4, 0, 1, 0.001)) : si.smoo;
stiff    = matG(hslider("[2]Membrane Stiffness", 0.5, 0, 1, 0.001)) : si.smoo;
caseAmt  = matG(hslider("[3]Case Resonance", 0.5, 0, 1, 0.001)) : si.smoo;
brayAmt  = matG(hslider("[4]Bray Buzz", 0.35, 0, 1, 0.001)) : si.smoo;
chladni  = matG(hslider("[5]Chladni Modes", 0, 0, 1, 0.001)) : lag(0.05);
chExp    = matG(hslider("[6]Chladni Exponent", 1.9, 1.4, 2.4, 0.001)) : lag(0.05);
vowelBias = matG(hslider("[7]Vowel", 0, -1, 1, 0.001)) : lag(0.03);
// Layers: any body class can be added to the one the Class setting chooses (0 none, 1 full)
layBell   = matG(hslider("[8]Bell Layer", 0, 0, 1, 0.001)) : si.smoo;
layMemb   = matG(hslider("[9]Membrane Layer", 0, 0, 1, 0.001)) : si.smoo;
layRod    = matG(hslider("[10]Rod Layer", 0, 0, 1, 0.001)) : si.smoo;
layTongue = matG(hslider("[11]Tongue Layer", 0, 0, 1, 0.001)) : si.smoo;
// Shell: the bowl's modes from Rayleigh's thin-ring law, f(n) ~ n(n^2 - 1)/sqrt(n^2 + 1), n = 2, 3, ...
shell     = matG(hslider("[12]Shell", 0, 0, 1, 0.001)) : si.smoo;
// Water in the glass (the glass harp's way of tuning): it damps the glass and lowers its upper modes
water     = matG(hslider("[13]Water", 0, 0, 1, 0.001)) : si.smoo;
irreg     = matG(hslider("[14]Irregularity", 0, 0, 1, 0.001)) : si.smoo;
warmup    = envG(hslider("[3]Warm-up", 0, 0, 1, 0.001)) : si.smoo;
lift      = envG(hslider("[4]Lift", 0, 0, 1, 0.001)) : si.smoo;

tunG(x)  = top(vgroup("[5]Tuning", x));
temperament = tunG(nentry("[0]Temperament [style:menu{'Equal':0;'Kirnberger III':1;'Werckmeister III':2;'Meantone 1-4 comma':3;'Vallotti':4;'Young':5;'Pythagorean':6}]", 1, 0, 6, 1));
// 1: the host's key frequency is used as it comes (a Scala tuning computed by the plugin), no temperament added
extTune  = tunG(hslider("[2]External Tuning", 0, 0, 1, 1));
homeKey  = tunG(nentry("[1]Home Key [style:menu{'C':0;'C#':1;'D':2;'Eb':3;'E':4;'F':5;'F#':6;'G':7;'Ab':8;'A':9;'Bb':10;'B':11}]", 0, 0, 11, 1));

drift    = clkG(hslider("[0]Clockwork Drift", 0.35, 0, 1, 0.001)) : si.smoo;
swellR   = clkG(hslider("[2]Swell Ratio", 5, 2, 16, 0.001)) : lag(0.08) : max(2.0);
overLvl  = clkG(hslider("[3]Overtone Level", 1, 0, 4, 0.001)) : si.smoo;
dRate    = clkG(hslider("[1]Drift Rate [unit:Hz]", 0.5, 0.02, 4, 0.001)) : si.smoo;

reso     = resG(hslider("[0]Resonance-Feedback", 0.6, 0, 0.98, 0.001)) : si.smoo;

att      = envG(hslider("[0]Attack [unit:s]", 0.08, 0.001, 4, 0.001));
rel      = envG(hslider("[1]Release [unit:s]", 1.2, 0.01, 8, 0.001));
outLvl   = envG(hslider("[2]Level", 0.7, 0, 1, 0.001)) : si.smoo;

//============================================================================
// UTILITIES
//============================================================================
clip(lo, hi, x) = max(lo, min(hi, x));
lag(t) = si.smooth(ba.tau2pole(t));
// Waveguide loops use a 2 Hz DC blocker: the 35 Hz pole of fi.dcblocker adds
// up to 5 samples of frequency-dependent phase at 220 Hz and detunes the
// upper partials of a delay-line loop. All other loops use fi.dcblocker.
wgDC = fi.dcblockerat(2.0);
wgP  = (1.0 - ma.PI*2.0/ma.SR)/(1.0 + ma.PI*2.0/ma.SR);   // pole of wgDC

// Phase delay (samples) of H(z) = (b0 + b1 z^-1) / (1 + a1 z^-1) at w rad/sample.
// Used to keep every waveguide fundamental exactly in tune.
pd1(b0, b1, a1, w) = (atan2(b1*sin(w), b0 + b1*cos(w)) - atan2(a1*sin(w), 1.0 + a1*cos(w)))/w;

// Phase-stable complex one-pole modal resonator (safe under audio-rate FM).
// Peak gain at resonance ~ g/2 for a real sinusoid, in phase (velocity-like).
cmode(f, t60, g, x) = (loop ~ (_, _)) : (_, !)
with {
  fc = clip(1.0, 0.45*ma.SR, f);
  w  = 2.0*ma.PI*fc/ma.SR;
  r  = pow(0.001, 1.0/(max(t60, 0.005)*ma.SR));
  c  = r*cos(w);
  s  = r*sin(w);
  loop(re, im) = c*re - s*im + x*(1.0 - r)*g, s*re + c*im;
};

// Modal bank with cross-FM between upper partials. The FM feedback loop
// carries a DC blocker and tanh soft clipper.
modalFM(N, ratio, amp, t60, fmd, fr, x) = (bank ~ fmPath) : (!, _)
with {
  mode(i, fm) = cmode(fr*ratio(i)*(1.0 + fmd*fm*(i >= 2)*(1 - 2*(i % 2))), t60(i), 50.0*amp(i), x)
              * (fr*ratio(i) < 0.45*ma.SR);
  bank(fm) = par(i, N, mode(i, fm)) <: (par(i, N, *(i >= 2)) :> _), (si.bus(N) :> *(0.12));
  fmPath = fi.dcblocker : *(2.5) : ma.tanh;
};

// Dispersive digital waveguide: N first-order all-passes (coef a < 0 bends
// upper partials sharp), loss low-pass, DC blocker and tanh inside the loop.
// Delay length is compensated so the fundamental stays exactly at fr.
dwg(fr, N, a, t60, damp, x) = ((+(x*(1.0 - g)*25.0) : core) ~ fbk) : *(0.12)
with {
  f    = clip(20.0, 0.45*ma.SR, fr);
  L    = ma.SR/f;
  w    = 2.0*ma.PI*f/ma.SR;
  dmax = 0.5*L/N;
  aa   = max(a, min(0.0, (1.0 - dmax)/(1.0 + dmax)));
  comp = 1.0 + N*pd1(aa, 1.0, aa, w) + pd1(1.0 - damp, 0.0, 0.0 - damp, w) + pd1(1.0, -1.0, 0.0 - wgP, w);
  dl   = clip(1.5, 8180.0, L - comp);
  g    = pow(0.001, 1.0/(max(t60, 0.01)*f));
  core = de.fdelay(8192, dl) : seq(i, N, fi.tf1(aa, 1.0, aa)) : fi.tf1(1.0 - damp, 0.0, 0.0 - damp);
  fbk  = wgDC : *(g) : ma.tanh;
};

//============================================================================
// PER-VOICE CONTROL SIGNALS
//============================================================================
env = gate : si.smooth(ba.tau2pole(select2(gate > 0, rel*0.3, att*0.3)));

pressK = pressRaw*(1.0 + 0.18*irreg*keyHash(2)) : max(0.0) : min(1.0);
pFast = pressK : lag(0.045);
pSlow = pressK : lag(0.35);
mFast = moistRaw : lag(0.045);
mSlow = moistRaw : lag(0.35);
moist = mFast;

// Movement detector: Pressure or Moisture gestures trigger physical artifacts.
// gesture speed, not step edges: stepped automation or 7-bit MIDI CC must not fire bursts
chg = min(1.0, 5.0*(abs(pFast - pSlow) + abs(mFast - mSlow))) : lag(0.12);

P = pFast*(0.55 + 0.45*gain)*env;

// Per-voice hash: every voice runs its clockwork at different, unsynced rates.
vh1 = ma.frac(freq*0.01731 + 0.31);
vh2 = ma.frac(freq*0.02917 + 0.77);

//============================================================================
// COMPONIUM ENGINE: smoothed sample-and-hold random LFOs
//============================================================================
rlfo(i, r) = no.noises(10, i) : ba.sAndH(trig) : si.smooth(c) : si.smooth(c)
with {
  ph   = os.lf_sawpos(r);
  trig = ph < ph';
  c    = ba.tau2pole(0.3/max(r, 0.01));
};

lfoMorph = rlfo(0, dRate*(0.55 + 0.5*vh1));
lfoFM    = rlfo(1, dRate*(1.30 + 0.8*vh2));
lfoSwell = rlfo(2, dRate*(0.40 + 0.3*vh2));
lfoVowel = rlfo(3, dRate*(0.80 + 0.5*vh1));
lfoShim  = rlfo(4, dRate*(2.10 + 0.9*vh1));

// (a) Material Morph drift
morph  = clip(0.0, 3.0, morphUI + 1.2*drift*lfoMorph);
// each body sounds by its nearness to the Class setting, or by its own layer, whichever is more; the sum is
// held to what two neighbouring classes give at most (sqrt 2), so added layers never overdrive the coupling
wRaw(i) = max(cos(min(1.0, abs(morph - i))*ma.PI*0.5), ba.take(i + 1, (layBell, layMemb, layRod, layTongue)));
wSum    = wRaw(0) + wRaw(1) + wRaw(2) + wRaw(3);
wgt(i)  = wRaw(i)*min(1.0, 1.4143/max(wSum, 0.001));

// (b) audio-rate FM depth between upper partials
fmDepth = drift*0.015*(0.6 + 0.4*lfoFM) + 0.03*grit*pFast;

//============================================================================
// PITCH-SLIP INSTABILITIES
//============================================================================
slipRate  = 0.3 + 10.0*moist*grit + 30.0*chg*grit;
slipTrig  = no.noises(10, 5) > (1.0 - 2.0*slipRate/ma.SR);
slipAmp   = 0.4 + 0.6*abs(no.noises(10, 6));
slipEnv   = (slipTrig*slipAmp : (max ~ *(ba.tau2pole(0.06)))) : lag(0.018);
slipDepth = grit*(0.004 + 0.035*moist) + 0.02*chg*grit;
// Period temperaments, cents from equal temperament with A held at 440 Hz
// (Kirnberger III 1779: C-G-D-A-E narrowed 1/4 syntonic comma, F#-C# by the schisma;
//  Werckmeister III 1691: C-G-D-A and B-F# narrowed 1/4 Pythagorean comma; 1/4-comma meantone)
tEq = par(i, 12, 0.0);
tK3 = 10.26, 0.49, 3.42, 4.40, -3.42, 8.31, 0.49, 6.84, 2.44, 0.0, 6.35, -1.47;
tW3 = 11.73, 1.96, 3.91, 5.87, 1.96, 9.78, 0.0, 7.82, 3.91, 0.0, 7.82, 3.91;
tMT = 10.26, -13.69, 3.42, -20.53, -3.42, -27.37, -10.26, 6.84, -17.11, 0.0, -23.95, -6.84;
// Vallotti (F-C-G-D-A-E-B narrowed 1/6 Pythagorean comma), Young II (C-G-D-A-E-B-F# narrowed 1/6 PC),
// Pythagorean (pure fifths, the wolf between G# and Eb); derived from the fifths, A at 0
tVa = 5.87, 0.0, 1.96, 3.91, -1.96, 7.82, -1.96, 3.91, 1.96, 0.0, 5.87, -3.91;
tYo = 5.87, -3.91, 1.96, 0.0, -1.96, 3.91, -5.87, 3.91, -1.96, 0.0, 1.96, -3.91;
tPy = -5.87, 7.82, -1.96, -11.73, 1.96, -7.82, 5.87, -3.91, 9.78, 0.0, -9.78, 3.91;
noteNum = 69.0 + 12.0*log(max(freq, 1.0)/440.0)/log(2.0);
pc = int(fmod(floor(noteNum + 0.5) - homeKey + 1200.0, 12.0));
cents = ((tEq : ba.selectn(12, pc)), (tK3 : ba.selectn(12, pc)), (tW3 : ba.selectn(12, pc)), (tMT : ba.selectn(12, pc)),
         (tVa : ba.selectn(12, pc)), (tYo : ba.selectn(12, pc)), (tPy : ba.selectn(12, pc)) : ba.selectn(7, int(temperament))) * (extTune < 0.5);
fT = freq*pow(2.0, cents/1200.0);
// Each glass its own (Irregularity): a fixed offset per key in pitch and in how it takes the finger
keyHash(k) = ma.frac(sin(floor(noteNum + 0.5)*12.9898 + k*78.233)*43758.5453)*2.0 - 1.0;
irrDetune = 1.0 + irreg*0.0025*keyHash(1);
// Warm-up: friction heats the glass while it is played and its pitch sinks a little (up to 8 cents)
warmth  = (gate > 0.5) : si.smooth(ba.tau2pole(25.0));
warmF   = 1.0 - warmup*warmth*0.0046;
// Water: a sloshing column of water in the glass sways its pitch slightly
sloshF  = 1.0 + water*0.0012*os.osc(1.4 + 0.5*vh1);
f0 = fT*irrDetune*warmF*sloshF*(1.0 - slipDepth*slipEnv);

//============================================================================
// 1. NONLINEAR STICK-SLIP FRICTION EXCITER
//============================================================================
// outputs: (force into the bodies, period-doubled growl component)
exciter(fb) = ma.tanh(raw*drive)/ma.tanh(drive), P*fr*growl*sub
with {
  vb    = (0.12 + 0.55*bowSpeed)*(0.3 + 0.7*env);
  // stickiness: dry = sharp stick-slip, wet = smooth slipping
  k     = (1.6 + 1.2*(1.0 - moist))/vb;
  phi(x) = x*k*exp(0.5 - 0.5*(k*x)*(k*x));
  fr    = phi(vb - fb);
  // period-doubling flip-flop clocked by the body's own zero crossings
  fbl   = fb : fi.lowpass(2, min(freq*1.3, 0.4*ma.SR));
  zc    = (fbl > 0.0) & (fbl' <= 0.0);
  flip  = zc : (+ : %(2)) ~ _;
  sub   = flip*2 - 1;
  growl = grit*min(1.0, 2.5*chg + 2.5*max(0.0, pFast - 0.7));
  rosin = grit*(1.0 - moist)*0.35*no.noises(10, 7);
  // slip transients: each stick->slip release injects a broadband tick
  tick  = abs(fr - fr') : min(1.0);
  scrape = (0.15 + 0.85*grit)*(1.0 - 0.6*moist)*tick*3.0*no.noises(10, 9);
  raw   = P*fr*(1.0 + 0.85*growl*sub) + P*abs(fr)*rosin + P*scrape;
  // nonlinear harmonic blooming
  drive = 1.5 + 7.0*grit*(0.25 + chg + 0.5*pFast);
};

//============================================================================
// 2. MATERIAL MATRIX
//============================================================================
// --- 0: Spun Crystal Glass --------------------------------------------------
glassB    = thick*(0.15 + 0.85*pFast)*0.0012;
// modes come in split pairs (imperfect bowl): the pair beats as the bowl turns
gH(n)     = (n + 1)*sqrt(1.0 + glassB*((n + 1)*(n + 1) - 1));
// Chladni (1787): f ~ (m + 2n)^p; blended in from the harmonic glass, fundamental fixed
gC(n)     = pow((n + 2)/2.0, chExp);
ringLaw(k) = k*(k*k - 1.0)/sqrt(k*k + 1.0);
gR(n)     = ringLaw(n + 2.0)/ringLaw(2.0);
waterF(n) = 1.0 - water*0.035*n/(1.0 + 0.2*n);   // added mass lowers the upper modes; the fundamental is the key
// with Shell and Water at 0 the original expression is used exactly, so earlier sounds are unchanged
gOld(i)   = (1.0 - chladni)*gH(int(i/2)) + chladni*gC(int(i/2)) + (i % 2)*(0.6 + 0.8*int(i/2))*(1.0 + 2.0*drift)/max(f0, 20.0);
gNew(i)   = ((1.0 - chladni)*((1.0 - shell)*gH(int(i/2)) + shell*gR(int(i/2))) + chladni*gC(int(i/2)))*waterF(int(i/2))
          + (i % 2)*(0.6 + 0.8*int(i/2))*(1.0 + 2.0*drift)/max(f0, 20.0);
gRatio(i) = select2((shell > 0.0001) | (water > 0.0001), gOld(i), gNew(i));
gAmp(i)   = 0.7/pow(int(i/2) + 1, 0.45);
gT60(i)   = select2(water > 0.0001, (1.0 + 9.0*reso*reso)/(1.0 + 0.18*int(i/2)), (1.0 + 9.0*reso*reso)/(1.0 + 0.18*int(i/2))*(1.0 - 0.65*water));
glassAP   = 0.0 - thick*(0.15 + 0.6*pFast);
glass(x)  = 0.7*modalFM(12, gRatio, gAmp, gT60, fmDepth, f0, x)
          + 0.45*dwg(f0, 4, glassAP, 1.5 + 6.0*reso*reso, 0.12, x);

// --- 1: Liquid Mercury Membrane --------------------------------------------
mRatio(i) = ba.take(i + 1, (1.0, 1.59, 2.14, 2.30, 2.65, 2.92));
mAmp(i)   = ba.take(i + 1, (1.0, 0.45, 0.38, 0.32, 0.27, 0.24));
mT60(i)   = (0.35 + 2.5*reso*reso)/(1.0 + 0.3*i);
mercury(x) = mb ~ ampPath
with {
  // tension modulation: amplitude-dependent pitch bend + pressure stiffening
  mb(a)   = modalFM(6, mRatio, mAmp, mT60, 1.5*fmDepth,
                    f0*(1.0 + 0.08*stiff*a*a + 0.03*stiff*pFast + 0.004*drift*lfoShim), x);
  ampPath = fi.dcblocker : ma.tanh : abs : lag(0.03);
};

// --- 2: Bowed Metal Spring -------------------------------------------------
springA   = 0.0 - (0.82 + 0.08*drift*lfoShim);
spring(x) = 2.6*dwg(f0*(1.0 + 0.0015*drift*lfoShim), 8, springA, 2.0 + 10.0*reso*reso, 0.06, x);

// --- 3: Panharmonicon Reed -------------------------------------------------
vowel = clip(0.0, 2.0, 1.0 + vowelBias + 0.9*drift*lfoVowel + 0.8*(pFast - 0.5));
vInterp(x0, x1, x2) = select2(vowel < 1.0, x1 + (x2 - x1)*(vowel - 1.0), x0 + (x1 - x0)*vowel);
// formant tables: "o" -> "a" -> "i"
frO(i) = ba.take(i + 1, (450, 800, 2830, 3500, 4950));
frA(i) = ba.take(i + 1, (800, 1150, 2900, 3900, 4950));
frI(i) = ba.take(i + 1, (270, 2140, 2950, 3900, 4950));
gnO(i) = ba.take(i + 1, (0, -11, -22, -22, -50));
gnA(i) = ba.take(i + 1, (0, -6, -32, -20, -50));
gnI(i) = ba.take(i + 1, (0, -12, -26, -26, -44));
fBw(i) = ba.take(i + 1, (70, 90, 110, 130, 140));
fband(i) = fi.resonbp(min(fc, 0.45*ma.SR), fc/fBw(i), ba.db2linear(vInterp(gnO(i), gnA(i), gnI(i))))
with { fc = vInterp(frO(i), frA(i), frI(i)); };
formants = _ <: (par(i, 5, fband(i)) :> _), _ : (*(1.0), *(0.22)) :> _;

reed(x) = (junction ~ bore) : formants
with {
  f     = clip(20.0, 0.45*ma.SR, f0);
  Lr    = 0.5*ma.SR/f;
  w     = 2.0*ma.PI*f/ma.SR;
  pl    = 0.3;
  comp  = 1.0 + pd1(1.0 - pl, 0.0, 0.0 - pl, w) + pd1(1.0, -1.0, 0.0 - wgP, w);
  dl    = clip(1.5, 8180.0, Lr - comp);
  turb  = (0.04 + 0.3*moist + 0.25*grit*chg)*(no.noises(10, 8) : fi.lowpass(2, 3500.0));
  breath = env*(0.42 + 0.5*pFast)*(0.8 + 0.2*gain)*(1.0 + turb) + 0.1*x;
  junction(ret) = breath + pd*rt
  with {
    pd = (0.0 - 0.95)*ret - breath;
    rt = clip(-1.0, 1.0, 0.7 - 0.3*pd);
  };
  bore = de.fdelay(8192, dl) : fi.tf1(1.0 - pl, 0.0, 0.0 - pl) : wgDC : ma.tanh;
};

//============================================================================
// 4. CROSS-COUPLED BODY NETWORK
//============================================================================
kappa = 0.5*reso*env;

bodyBank(c0, c1, c2, c3, x) = glass(x + c0), mercury(x + c1), spring(x + c2), reed(x + c3);

couple(o0, o1, o2, o3) = kappa*(S - wgt(0)*y0), kappa*(S - wgt(1)*y1),
                         kappa*(S - wgt(2)*y2), kappa*(S - wgt(3)*y3)
with {
  y0 = o0 : fi.dcblocker : ma.tanh;
  y1 = o1 : fi.dcblocker : ma.tanh;
  y2 = o2 : fi.dcblocker : ma.tanh;
  y3 = o3 : fi.dcblocker : ma.tanh;
  S  = wgt(0)*y0 + wgt(1)*y1 + wgt(2)*y2 + wgt(3)*y3;
};

bodyNet = bodyBank ~ couple;

//============================================================================
// 3c. CLOCKWORK SWELLS (fifth, octave, minor seventh) + STEREO MIX
//============================================================================
swell(ratio, rmul, m) = m*os.osc(f0*(ratio - 1.0))*sw : cmode(min(f0*ratio, 0.45*ma.SR), 1.0 + 3.0*reso, 50.0) : *(0.06)
with {
  ph = os.lf_sawpos(dRate*rmul*(1.0 + 0.25*lfoSwell));
  sw = drift*pow(0.5 - 0.5*cos(2.0*ma.PI*ph), 2.0)*(0.7 + 0.3*lfoSwell);
};

// Wooden case: fixed low-Q soundbox modes driven by the contact force. They do
// not follow the played pitch, so every note carries the same object colour.
caseF(i) = ba.take(i + 1, (190, 320, 480, 730, 1060, 1540, 2290, 3420));
caseQ(i) = ba.take(i + 1, (5, 6, 7, 8, 9, 10, 11, 12));
caseBody = _ <: par(i, 8, fi.resonbp(caseF(i)*(0.85 + 0.3*thick), caseQ(i), 1.0)) :> _;

// Bray pins (Renaissance harp buzzers): one-sided contact at the vibration peaks
// produces a rattling, high-passed buzz.
bray(y) = (y - clip(0.0 - gap, gap, y)) : fi.highpass(2, 1200.0) : *(10.0*brayAmt)
with { gap = (y : an.amp_follower_ar(0.002, 0.08))*(1.0 - 0.75*brayAmt) + 1.0e-6; };

mixer(o0, o1, o2, o3, fc, gs) = mix, outL, outR
with {
  caseOut = fc : caseBody : *(0.25*caseAmt*caseAmt);
  // subharmonic growl resonances (f0/2 and 3f0/2) excited by the period-doubled force
  growl = (gs : cmode(f0*0.5, 0.3, 50.0))*0.03 + (gs : cmode(f0*1.5, 0.25, 50.0))*0.015;
  // `mix` feeds the friction loop; case and bray radiate only (kept out of the
  // loop, where they drive the spring into broadband chaos)
  mix  = wgt(0)*o0 + wgt(1)*o1 + wgt(2)*o2 + wgt(3)*o3 + growl;
  // vowel colours every body a little (the free reed gets its full formants in its own bore)
  f2   = 1150.0*pow(2.0, vowelBias);
  rad0 = mix + bray(mix) + caseOut;
  rad  = rad0 + abs(vowelBias)*0.6*(rad0 : fi.resonbp(min(f2, 0.4*ma.SR), 3.0, 1.0));
  // corps sonore: the body's own octave, twelfth and seventeenth
  s5   = swell(3.0, 1.0, mix);
  s8   = swell(2.0, 0.6667, mix);
  s7   = swell(swellR, 0.75, mix)*overLvl;
  pan  = 0.5 + 0.3*(vh1*2.0 - 1.0);
  dry  = rad + 0.8*s8;
  outL = dry*sqrt(1.0 - pan) + 0.9*s5 + 0.3*s7;
  outR = dry*sqrt(pan) + 0.9*s7 + 0.3*s5;
};

// Exciter <-> resonator cross-feedback (DC blocker + tanh in the loop)
fbAmt  = 1.5 + 2.0*reso;
fbPath = fi.dcblocker : *(fbAmt) : ma.tanh;

//============================================================================
// STOPS: plucked, blown and mechanical layers that share the voice's key and tuning
//============================================================================
stpG(x)  = top(vgroup("[5]Stops", x));
glassLvl = stpG(hslider("[0]Glass Level", 1, 0, 1, 0.001)) : si.smoo;
jackLvl  = stpG(hslider("[1]Jack Level", 0, 0, 1, 0.001)) : si.smoo;
pluckPos = stpG(hslider("[2]Pluck Position", 0.13, 0.04, 0.5, 0.001));
quill    = stpG(hslider("[3]Quill Hardness", 0.6, 0, 1, 0.001));
buffStop = stpG(hslider("[4]Buff Stop", 0, 0, 1, 0.001)) : si.smoo;
choirs   = stpG(hslider("[5]Choirs", 1, 0, 3, 0.001)) : si.smoo;
// Lute stop: the jacks pluck close to the nut, thin and nasal
luteStop = stpG(hslider("[27]Lute Stop", 0, 0, 1, 1)) : si.smoo;
combLvl  = stpG(hslider("[6]Comb Level", 0, 0, 1, 0.001)) : si.smoo;
tineHard = stpG(hslider("[7]Tine Hardness", 0.5, 0, 1, 0.001));
tineDec  = stpG(hslider("[8]Tine Decay [unit:s]", 3, 0.3, 10, 0.01));
pipeLvl  = stpG(hslider("[9]Pipe Level", 0, 0, 1, 0.001)) : si.smoo;
pipeReg  = stpG(hslider("[10]Pipe Register", 1, 0, 2, 0.001)) : si.smoo;
pipeFlue = stpG(hslider("[11]Pipe Flue", 0.5, 0, 1, 0.001)) : si.smoo;
chiffAmt = stpG(hslider("[12]Chiff", 0.4, 0, 1, 0.001));
pedalAmt = stpG(hslider("[13]Pedal", 0, 0, 1, 0.001)) : si.smoo;
actLvl   = stpG(hslider("[14]Action Level", 0, 0, 1, 0.001)) : si.smoo;
actType  = stpG(hslider("[15]Action", 0, 0, 4, 1));
actVar   = stpG(hslider("[16]Action Variation", 0.5, 0, 1, 0.001));
trumpetL = stpG(hslider("[17]Trumpet", 0, 0, 1, 0.001)) : si.smoo;
// Speech: how slowly the pipes speak and fall silent (0: as voiced)
pipeSpeech = stpG(hslider("[28]Pipe Speech", 0, 0, 1, 0.001));
// The reed rank: trumpet, clarinet (cylindrical bore, odd partials) or oboe (conical bore, all partials, nasal formants)
reedStop = stpG(hslider("[29]Reed Stop", 0, 0, 2, 1));
// Wind from the bellows, set by the plugin: 1 full, lower as the reservoir sags
windP    = 1.0 - (1.0 - stpG(hslider("[30]Wind", 1, 0.7, 1.1, 0.0001)) : si.smoo);

keyDown = gate > gate';            // one-sample trigger at note-on
keyUp   = gate < gate';            // and at note-off
decayTo(t) = + ~ *(exp(-6.91/(max(t, 0.001)*ma.SR)));   // impulse -> exponential decay reaching -60 dB at t
burst(a, r) = keyDown : en.ar(a, r);

// A struck or released mode: impulse in, damped cosine out (starts at full displacement).
ring(f, t60) = fi.tf2(1.0, 0.0 - r*cos(w), 0.0, -2.0*r*cos(w), r*r)
with { fc = clip(20.0, 0.45*ma.SR, f); w = 2.0*ma.PI*fc/ma.SR; r = exp(-6.91/(max(t60, 0.002)*ma.SR)); };

// a fresh random value in -1..1 held from each trigger
held(i, trig) = no.noises(16, i) : ba.sAndH(trig);

//----------------------------------------------------------------------------
// Harpsichord jacks. Each key has one or two strings (two unison 8ft choirs, or 8ft and 4ft), plucked
// by a quill at a point along the string. The loop carries the string's stiffness (two all-pass
// sections) and its losses; the buff stop presses felt on the strings. Both strings drive a soundboard
// with its own resonances; the damper cloth falls on them when the key rises.
// Choirs: 1 x 8 ft, 2 x 8 ft, 8 ft and 4 ft, or both 8 ft choirs and the 4 ft coupled (3)
jacks = (str(fT, 1.0) + str(fB, 0.0)*min(1.0, choirs) + str(fT*2.0, 0.5)*(choirs > 2.5) + dampN) : sbd : *(0.35*jackLvl*(0.6 + 0.4*gain))
with {
  fB    = select2((choirs > 1.5) & (choirs < 2.5), fT*1.0019, fT*2.0);
  b     = 0.12 + 0.72*buffStop;
  ap    = -0.12 - 0.1*(1.0 - buffStop);                 // string stiffness
  t60   = select2(gate > 0, 0.16, (2.5 + 7.5*(1.0 - buffStop))*sqrt(220.0/max(fT, 40.0))) : lag(0.012);
  str(f, side) = exc(f, side) : (+ : de.fdelay(4096, dl)) ~ (lf : *(gk))
  with {
    w   = 2.0*ma.PI*f/ma.SR;
    L   = ma.SR/max(f, 20.0);
    comp = 1.0 + 0.5 + pd1(1.0 - b, 0.0, 0.0 - b, w) + 2.0*pd1(ap, 1.0, ap, w);
    dl  = clip(1.5, 4090.0, L - comp);
    gk  = pow(0.001, 1.0/(t60*f));
    lf  = _ <: (_ + _')*0.5 : fi.tf1(1.0 - b, 0.0, 0.0 - b) : fi.tf1(ap, 1.0, ap) : fi.tf1(ap, 1.0, ap);
  };
  // the quill: it bends the string, slips off with a snap; the comb sets the pluck point
  pp(side) = (pluckPos + 0.03*side)*(1.0 - luteStop) + 0.035*luteStop;
  exc(f, side) = (pull + snap) <: _, (_ : de.fdelay(4096, clip(1.0, 4090.0, ma.SR/max(f, 20.0)*pp(side)))) : -
  with {
    pull = burst(0.0004, 0.001 + 0.004*(1.0 - quill))*(0.75 + 0.25*no.noise) : fi.lowpass(1, 600.0 + 9000.0*quill);
    snap = burst(0.00003, 0.0004)*no.noise : fi.highpass(2, 3000.0) : *(0.35*quill);
  };
  dampN = keyUp : en.ar(0.002, 0.04) : *(no.noise : fi.bandpass(1, 300.0, 2400.0)) : *(0.06);
  sbF(i) = ba.take(i + 1, (94, 187, 276, 401, 585, 830, 1240, 1880, 2740));
  sbQ(i) = ba.take(i + 1, (8, 9, 10, 10, 11, 12, 12, 13, 14));
  sbd   = _ <: _*0.45, (par(i, 9, fi.resonbp(sbF(i), sbQ(i), 1.0)) :> *(0.5)) :> _;
};

//----------------------------------------------------------------------------
// Music-box comb (Swiss cylinder movement, Favre 1796). A pin on the cylinder lifts the steel tine and
// lets it go from the tip: a hard tick, then the tine rings from full displacement. Bending modes
// 1 : 6.267 : 17.547 : 34.386 (clamped-free bar) and two twisting modes, each doubled as in the
// "sublime harmonie" combs, two tines a few cents apart that beat. A tine let go from full bend rings
// slightly sharp and settles (the ping). Upper modes die fast; lead weights make bass tines ring longer
// and darker. A damper buzzes against a tine still ringing when the pin returns. The tines are too
// small to move air at their fundamental: the sound reaches the room through the comb's brass bed and
// a small wooden case, which pass little below 600 Hz and colour the rest.
combTines = (modes + scrape + buzz) : base : *(0.2*combLvl*(0.5 + 0.5*gain))
with {
  ratio(k) = ba.take(k + 1, (1.0, 3.53, 6.267, 10.9, 17.547, 34.386));
  amp(k)   = ba.take(k + 1, (1.0, 0.1, 0.36, 0.07, 0.16, 0.06))*select2(k > 0, 1.0, 0.15 + 1.7*tineHard);
  dec(k)   = tineDec*weight*ba.take(k + 1, (1.0, 0.45, 0.32, 0.22, 0.13, 0.07));
  weight   = clip(0.6, 2.2, sqrt(330.0/max(fT, 60.0)));
  release  = keyDown : de.delay(4096, int(0.006*ma.SR));
  beat(k)  = (0.3 + 0.9*vh2)*(1.0 + 0.4*k);
  mode(k)  = release <: (ring(fT*ratio(k), dec(k))*0.58, ring(fT*ratio(k) + beat(k), dec(k)*0.9)*0.42) :> *(amp(k));
  modes    = sum(k, 6, mode(k));
  scrape   = burst(0.0008, 0.006)*no.noise : fi.bandpass(2, 2800.0, 9000.0) : *(0.12 + 0.3*tineHard);
  energy   = modes : an.amp_follower(0.15);
  buzz     = burst(0.0004, 0.03)*(no.noise : fi.resonbp(min(fT*4.0, 0.4*ma.SR), 4.0, 1.0))*min(1.0, energy*30.0)*0.35;
  bF(i)    = ba.take(i + 1, (215, 410, 640, 980, 1500));
  base     = _ <: _*0.7, (par(i, 5, fi.resonbp(bF(i), 6.0 + i, 1.0)) :> *(0.45)) :> _;
};

combBox = (modes + tick + scrape + buzz) : box : *(1.6*(0.5 + 0.5*gain))
with {
  ratio(k) = ba.take(k + 1, (1.0, 3.53, 6.267, 10.9, 17.547, 34.386));
  amp(k)   = ba.take(k + 1, (1.0, 0.12, 0.55, 0.1, 0.3, 0.12))*select2(k > 0, 1.0, 0.25 + 1.75*tineHard);
  dec(k)   = tineDec*weight*ba.take(k + 1, (0.8, 0.3, 0.2, 0.12, 0.07, 0.035));
  weight   = clip(0.6, 2.2, sqrt(330.0/max(fT, 60.0)));
  release  = keyDown : de.delay(4096, int(0.006*ma.SR));
  ping     = release : decayTo(0.09);
  sharp(k) = 1.0 + (0.003 + 0.012*tineHard)*ping*(1.0 + 0.5*k);
  beat(k)  = (0.3 + 0.9*vh2)*(1.0 + 0.4*k);
  mode(k)  = release <: (ring(fT*ratio(k)*sharp(k), dec(k))*0.55, ring((fT*ratio(k) + beat(k))*sharp(k), dec(k)*0.9)*0.45) :> *(amp(k));
  modes    = sum(k, 6, mode(k));
  tick     = release : fi.resonbp(clip(2000.0, 0.4*ma.SR, 4200.0 + 5000.0*tineHard + 1200.0*vh2), 3.0, 1.0) : *(0.5 + 0.8*tineHard);
  scrape   = burst(0.0008, 0.006)*no.noise : fi.bandpass(2, 2800.0, 9000.0) : *(0.12 + 0.3*tineHard);
  energy   = modes : an.amp_follower(0.15);
  buzz     = burst(0.0004, 0.03)*(no.noise : fi.resonbp(min(fT*4.0, 0.4*ma.SR), 4.0, 1.0))*min(1.0, energy*30.0)*0.35;
  bF(i)    = ba.take(i + 1, (620, 1150, 1780, 2650, 3900));
  box      = fi.highpass(2, 600.0) : _ <: _*0.35, (par(i, 5, fi.resonbp(bF(i), 7.0 + i, 1.0)) :> *(0.6)) :> fi.lowpass(1, 9000.0);
};

// Two layers of the comb, each with its own level: the steel tines (Comb Level) and the cylinder
// musical box's bell-like tines (Comb Style, 0 none)
combStyle = stpG(hslider("[18]Comb Style", 0, 0, 1, 0.001)) : si.smoo;
comb = (combTines + combBox*combStyle*0.45) : ma.tanh;   // the tanh keeps a hard, long comb from running away

//----------------------------------------------------------------------------
// Organ flue pipes: 16ft, 8ft and 4ft registers, stopped (odd partials) to open (all partials),
// with the chiff of the edge tone at the attack. Pedal adds the 16ft to notes below C3.
// The Panharmonicon's trumpet: a reed pipe, its brass tongue beating against the shallot, the bell
// lifting a formant near 1.2 kHz; brighter the harder it is blown.
pipes = (sum(r, 3, reg(r)) * wind + chiff + breathN + trumpet) : *(0.35*max(level, trumpetL))
with {
  isBass = fT < 130.81;
  level  = max(pipeLvl, pedalAmt*isBass);
  wReg(r) = max(0.0, 1.0 - abs(pipeReg - r)) + (r == 0)*pedalAmt*isBass;
  windOn  = windP < 0.9999;   // the bellows only act when the wind is short; at full wind the pipes are as voiced
  ft(r)   = select2(windOn, fT*ba.take(r + 1, (0.5, 1.0, 2.0)), fT*ba.take(r + 1, (0.5, 1.0, 2.0))*(1.0 + 0.04*(windP - 1.0)));   // pipes flatten as the wind falls
  part(f, k, a) = os.osc(f*k)*a*(f*k < 0.45*ma.SR);
  stopped(f) = part(f, 1, 1.0) + part(f, 3, 0.2) + part(f, 5, 0.07);
  open(f)    = part(f, 1, 1.0) + part(f, 2, 0.5) + part(f, 3, 0.32) + part(f, 4, 0.2) + part(f, 5, 0.12) + part(f, 6, 0.08);
  reg(r)  = wReg(r)*(stopped(ft(r))*(1.0 - pipeFlue) + open(ft(r))*pipeFlue*0.7);
  wind0   = gate : si.smooth(ba.tau2pole(select2(gate > 0, 0.05 + 1.0*pipeSpeech, 0.02 + 0.04*(1.0 - pipeFlue) + 1.5*pipeSpeech)));
  wind    = select2(windOn, wind0, wind0*windP);
  chiff   = burst(0.002, 0.04)*no.noise : fi.resonbp(min(2.0*fT*(1.0 + pipeFlue), 0.4*ma.SR), 5.0, 1.0) : *(7.0*chiffAmt);
  breathN = no.noise : fi.lowpass(2, 2500.0) : *(0.12*chiffAmt*wind);
  tongue  = os.sawtooth(fT) : fi.lowpass(2, min(1800.0 + 5000.0*gain, 0.4*ma.SR));
  trump   = tongue*0.4 + (tongue : fi.resonbp(1200.0, 3.0, 1.0))*0.8 + (tongue : fi.resonbp(2600.0, 4.0, 1.0))*0.3;
  oddP(k) = os.osc(fT*(2*k + 1))*(1.0/(2*k + 1))*(fT*(2*k + 1) < 0.45*ma.SR);
  clar    = sum(k, 6, oddP(k)) : fi.lowpass(2, min(1500.0 + 3500.0*gain, 0.4*ma.SR)) : *(1.1);
  oboe    = (tongue : fi.resonbp(1100.0, 4.0, 1.0))*0.9 + (tongue : fi.resonbp(2900.0, 5.0, 1.0))*0.45 + tongue*0.15;
  trumpet = (trump, clar, oboe : ba.selectn(3, int(reedStop))) * wind * trumpetL * 1.4;
};

//----------------------------------------------------------------------------
// Action: the sound of the instrument's own mechanism, each key a little different.
//   0 Ruckers harpsichord (Antwerp): quill click, jack rising, key bottoming; jack falling on the cloth
//   1 Silbermann tracker organ (Freiberg): tracker clack, pallet opening; pallet closing
//   2 Swiss cylinder movement: pin on the tine tip, ratchet; steel damper tick
//   3 Franklin armonica (1762): wet finger on the rim, a water drop; the finger lifting off
//   4 Componium (Winkel, 1821): lever click, gear teeth; detent snap
action = ba.selectn(5, int(actType), harps, organ, musicbox, armonica, componium) : *(0.6*actLvl*(0.5 + 0.5*gain))
with {
  v(i, trig, spread) = 1.0 + actVar*spread*held(i, trig);
  dn = keyDown; up = keyUp;
  knock(trig, f, t) = trig : ring(f, t);
  felt(trig, lo, hi, r) = trig : en.ar(0.001, r) : *(no.noise : fi.bandpass(1, lo, hi));
  harps = knock(dn, 4800.0*v(0, dn, 0.3), 0.012)*0.25 + knock(dn : de.delay(4096, int(0.004*ma.SR)), 1150.0*v(1, dn, 0.25), 0.025)*0.35
        + knock(dn : de.delay(4096, int(0.02*ma.SR)), 210.0*v(2, dn, 0.2), 0.05)*0.5 + felt(dn, 80.0, 600.0, 0.03)*0.3
        + knock(up : de.delay(4096, int(0.015*ma.SR)), 420.0*v(3, up, 0.25), 0.03)*0.45 + felt(up, 500.0, 2500.0, 0.035)*0.2;
  organ = knock(dn, 760.0*v(4, dn, 0.3), 0.03)*0.4 + knock(dn : de.delay(4096, int(0.006*ma.SR)), 640.0*v(5, dn, 0.3), 0.025)*0.3
        + knock(dn : de.delay(4096, int(0.012*ma.SR)), 115.0*v(6, dn, 0.15), 0.06)*0.6 + felt(dn, 60.0, 800.0, 0.08)*0.35
        + knock(up, 260.0*v(7, up, 0.2), 0.04)*0.5 + knock(up : de.delay(4096, int(0.01*ma.SR)), 1900.0*v(8, up, 0.3), 0.01)*0.15;
  musicbox = knock(dn, 5200.0*v(9, dn, 0.35), 0.06)*0.2 + knock(dn, 7300.0*v(10, dn, 0.3), 0.03)*0.12
        + knock(dn : de.delay(4096, int(0.009*ma.SR)), 2300.0*v(11, dn, 0.3), 0.015)*0.18
        + knock(up, 6100.0*v(12, up, 0.3), 0.02)*0.1;
  dropT = dn : de.delay(48000, int(ma.SR*(0.15 + 0.35*(0.5 + 0.5*held(13, dn)))));
  drop  = dropT : en.ar(0.0002, 0.012) : *(os.osc(2600.0 - 1300.0*(dropT : en.ar(0.0001, 0.012))*(1.0 + 0.2*held(14, dn))));
  armonica = felt(dn, 1200.0*v(15, dn, 0.3), 3600.0, 0.06)*0.25 + drop*0.25*(held(13, dn) > (-0.4))
        + knock(up, 85.0*v(14, up, 0.2), 0.05)*0.4 + felt(up, 200.0, 900.0, 0.02)*0.2;
  teeth = sum(k, 4, knock(dn : de.delay(4096, int(ma.SR*0.007*(k + 1)*v(k, dn, 0.4))), 3100.0*v(k + 4, dn, 0.25), 0.012))*0.15;
  componium = knock(dn, 2400.0*v(1, dn, 0.3), 0.02)*0.3 + teeth + knock(up, 1700.0*v(2, up, 0.3), 0.03)*0.35
        + knock(up : de.delay(4096, int(0.012*ma.SR)), 240.0*v(3, up, 0.2), 0.04)*0.3;
};

// Width and depth for each sounding layer: width spreads it across the stereo field (each note of a
// stop placed apart, the glass's own stereo widened or narrowed), depth sets it further back, losing
// highs and level to distance.
glassW = stpG(hslider("[19]Glass Width", 0.5, 0, 1, 0.001)) : si.smoo;
glassD = stpG(hslider("[20]Glass Depth", 0, 0, 1, 0.001)) : si.smoo;
jackW  = stpG(hslider("[21]Jacks Width", 0.5, 0, 1, 0.001)) : si.smoo;
jackD  = stpG(hslider("[22]Jacks Depth", 0, 0, 1, 0.001)) : si.smoo;
combW  = stpG(hslider("[23]Comb Width", 0.5, 0, 1, 0.001)) : si.smoo;
combD  = stpG(hslider("[24]Comb Depth", 0, 0, 1, 0.001)) : si.smoo;
pipeW  = stpG(hslider("[25]Pipes Width", 0.5, 0, 1, 0.001)) : si.smoo;
pipeD  = stpG(hslider("[26]Pipes Depth", 0, 0, 1, 0.001)) : si.smoo;
far(d)    = fi.lowpass(1, 16000.0*pow(0.08, d)) : *(1.0 - 0.45*d);
place(w, d, x) = x <: (*(sqrt(1.0 - p)), *(sqrt(p))) : (far(d), far(d))
with { p = 0.5 + 0.6*w*(vh1*2.0 - 1.0); };
widen(w, d) = _, _ <: ((+ : *(0.5)), (- : *(w))) <: (+, -) : (far(d), far(d));

// Lift: as the wet finger leaves the turning rim, a short squeal near the bowl's second mode
liftTrig = (gate < 0.5) & (gate' >= 0.5);
squeal = no.noise : fi.resonbp(min(fT*2.6, 0.4*ma.SR), 14.0, 1.0) : *(liftTrig : en.ar(0.003, 0.09)) : *(1.6*lift*glassLvl);
stopsLR = place(jackW, jackD, jacks), place(combW, combD, comb), place(pipeW, pipeD, pipes), place(0.5, 0.0, action), place(glassW, glassD, squeal)
        :> _, _;

voice = (((exciter : ((_ <: (bodyNet, _)), _) : mixer) ~ fbPath) : (!, *(glassLvl), *(glassLvl)) : widen(glassW, glassD)),
        stopsLR
      : ro.interleave(2, 2) : (+, +)
      : par(i, 2, *(outLvl*1.4) : ma.tanh : *(0.3));

// One shared Zita reverb on the summed voices. The poly engine runs `effect`
// once; `process = voice : dm.zita_light;` would run 6 reverbs (one per voice)
// and push 6 voices past real time in the browser.
process = voice;

// Tartini's third sound (heard 1714, published 1754) made physical: a gentle
// square-law nonlinearity in the shared case turns every pair of sounding
// voices into their difference tone. Runs once, on the summed voices.
thirdAmt = hslider("Third Sound", 0.3, 0, 1, 0.001) : si.smoo;
terzo(l, r) = l + t, r + t
with { m = 0.5*(l + r); t = m*m : fi.dcblocker : fi.lowpass(2, 1400.0) : *(6.0*thirdAmt); };
effect  = terzo : dm.zita_light;
