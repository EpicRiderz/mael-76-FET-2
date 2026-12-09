#pragma once
// MAEL76 compressor core (model v1, fitted to measurements). Pure C++, no JUCE dependency.
#include <algorithm>
#include <cmath>

namespace mael76
{
struct RatioSet { double k, T, W, c, fa, fr; };

// index 0..3 = ratio 4, 8, 12, 20 (static law + attack/release scale per ratio, from the fits)
static const RatioSet kRatios[4] = {
    { 0.799460045805608, -26.07413927431702, 1.0964636030276147, -0.05887911434942197, 0.0, 0.0 },
    { 0.8815372814555145, -23.465695628716013, 0.37603218603047406, -0.051358992187006756, -0.44077210548706425, -0.07489916489350178 },
    { 0.933908398395597, -21.84379505777363, 0.648201210603997, -0.012998402995370998, -0.9475737801048547, -0.08248930993876608 },
    { 0.9599639649894666, -20.06837090596649, 0.39791477829692473, -0.01799639817545982, -1.488487541884271, -0.1961911117047654 } };

// dynamic fit (ratio 4 reference); lt_* are natural logs of seconds at knob positions 1, 4, 7
static const double kLtAf[3] = { -7.716772504137169, -8.532954404788532, -13.479513354057875 };
static const double kLtAm = -5.724790481494345, kLtAs = 0.5263771748142343;
static const double kLtRf[3] = { 0.205541683940465, -0.5224961740301991, -2.847245106155145 };
static const double kLtRm = 0.17078394888503334, kLtRs = 1.132106063666441;
static const double kSm = 0.38996382202232893, kSs = 0.12678488101577398;
static const double kSm1 = -0.2954972518902693, kSs1 = -0.00041910384623224746, kBeta = 0.8137648086603158;

inline double knobInterp (const double v[3], double k)
{
    return v[0] * (k - 4) * (k - 7) / 18.0 + v[1] * (k - 1) * (k - 7) / -9.0 + v[2] * (k - 1) * (k - 4) / 18.0;
}

// PLACEHOLDER knob tapers (normalised 0..1 -> dB relative to the 0.5 position).
// Replace with the measured tables once the gain-probe data is in.
inline double inputTaperDb (double v)  { return v <= 0.001 ? -90.0 : (v - 0.5) * 40.0; }
inline double outputTaperDb (double v) { return v <= 0.001 ? -90.0 : (v - 0.5) * 40.0; }

class Compressor
{
public:
    void prepare (double sampleRate) { sr = sampleRate; reset(); updateCoeffs(); }
    void reset() { x[0] = x[1] = x[2] = 0.0; env = 1e-9; }

    // ratioIdx 0..3, attack/release knob positions 1..7
    void setParams (int ratioIdx, double attack, double release, double inputV, double outputV)
    {
        ratio = &kRatios[std::clamp (ratioIdx, 0, 3)];
        const double fa = ratio->fa, fr = ratio->fr;
        tauA[0] = std::exp (knobInterp (kLtAf, attack) + fa);
        tauA[1] = std::exp (kLtAm + fa);
        tauA[2] = std::exp (kLtAs);
        tauR[0] = std::exp (knobInterp (kLtRf, release) + fr);
        tauR[1] = std::exp (kLtRm + fr);
        tauR[2] = std::exp (kLtRs + fr);
        gL = std::pow (10.0, (9.0 + inputTaperDb (inputV)) / 20.0);
        gO = std::pow (10.0, outputTaperDb (outputV) / 20.0);
        updateCoeffs();
    }

    // Stereo-linked: both channels share one detector and one gain reduction.
    void processFrame (double& l, double& r)
    {
        const double ul = l * gL, ur = r * gL;
        const double ab = std::max (std::abs (ul), std::abs (ur));
        env = ab > env ? ab : env * det;
        const double L = 20.0 * std::log10 (env + 1e-12);
        const double T = staticGr (L);
        double sm = kSm + kSm1 * T / 30.0, ss = kSs + kSs1 * T / 30.0;
        sm = std::max (sm, 0.0); ss = std::max (ss, 0.0);
        if (sm + ss > 1.0) { const double q = sm + ss; sm /= q; ss /= q; }
        const double sh[3] = { 1.0 - sm - ss, sm, ss };
        double gr = x[0] + x[1] + x[2];
        const double slow = 1.0 + kBeta * gr / 30.0;
        for (int j = 0; j < 3; ++j)
        {
            const double tg = T * sh[j];
            const double rate = tg > x[j] ? aA[j] : 1.0 - std::exp (-1.0 / (sr * tauR[j] * slow));
            x[j] += rate * (tg - x[j]);
        }
        gr = x[0] + x[1] + x[2];
        const double g = std::pow (10.0, -gr / 20.0) * gO;
        l = ul * g;
        r = ur * g;
        lastGr = gr;
    }

    double getGainReductionDb() const { return lastGr; }

private:
    double staticGr (double L) const
    {
        const double z = (L - ratio->T) / ratio->W;
        double ex = std::max (L - ratio->T, 0.0);
        if (L > 15.0) ex = 15.0 - ratio->T;
        const double sp = z > 30.0 ? z : std::log1p (std::exp (z));
        return std::max (ratio->k * ratio->W * sp - ratio->c * ex * ex / 100.0, 0.0);
    }
    void updateCoeffs()
    {
        for (int j = 0; j < 3; ++j) aA[j] = 1.0 - std::exp (-1.0 / (sr * tauA[j]));
        det = std::exp (-1.0 / (sr * 0.004));
    }

    double sr = 48000.0, gL = 1.0, gO = 1.0, env = 1e-9, det = 0.0, lastGr = 0.0;
    double x[3] = { 0, 0, 0 }, tauA[3] = { 1e-3, 1e-3, 1.0 }, tauR[3] = { 1.0, 1.0, 1.0 }, aA[3] = { 0, 0, 0 };
    const RatioSet* ratio = &kRatios[0];
};
} // namespace mael76
