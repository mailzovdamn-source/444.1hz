#include "Presets.h"

namespace hz444 {
namespace {

FactoryPreset makePreset(const char* name, const char* category,
                         float masterGain, int osc1, int osc2, float osc2Level,
                         float detuneCents, float subLevel, float attack,
                         float decay, float sustain, float release,
                         float cutoff, float resonance, float delayMix,
                         float delayTime, float delayFeedback, float reverbMix,
                         bool monoMode = false, float drive = 0.05f,
                         float glide = 0.04f, float lfoRate = 2.0f, float lfoCut = 0.0f) {
    FactoryPreset fp;
    fp.name = name;
    fp.category = category;
    fp.parameters.masterGain = masterGain;
    fp.parameters.oscillator1 = osc1;
    fp.parameters.oscillator2 = osc2;
    fp.parameters.oscillator2Level = osc2Level;
    fp.parameters.detuneCents = detuneCents;
    fp.parameters.subLevel = subLevel;
    fp.parameters.attackSeconds = attack;
    fp.parameters.decaySeconds = decay;
    fp.parameters.sustain = sustain;
    fp.parameters.releaseSeconds = release;
    fp.parameters.cutoffHz = cutoff;
    fp.parameters.resonance = resonance;
    fp.parameters.delayMix = delayMix;
    fp.parameters.delayTimeSeconds = delayTime;
    fp.parameters.delayFeedback = delayFeedback;
    fp.parameters.reverbMix = reverbMix;
    fp.parameters.monoMode = monoMode;
    fp.parameters.driveAmount = drive;
    fp.parameters.glideSeconds = glide;
    fp.parameters.lfo1RateHz = lfoRate;
    fp.parameters.lfo1ToCutoff = lfoCut;
    return fp;
}

} // namespace

const std::vector<FactoryPreset>& factoryPresets() {
    static const std::vector<FactoryPreset> presets{
        // Оригинальные 18 пресетов
        makePreset("Glass Memory", "Atmosphere", 0.62f, 0, 3, 0.28f, 11.0f, 0.0f, 0.42f, 1.4f, 0.68f, 3.8f, 4200.0f, 0.16f, 0.27f, 0.46f, 0.42f, 0.42f),
        makePreset("Soft Signal", "Keys", 0.72f, 0, 1, 0.18f, 4.0f, 0.0f, 0.012f, 0.34f, 0.52f, 0.75f, 6200.0f, 0.08f, 0.18f, 0.26f, 0.22f, 0.22f),
        makePreset("Night Current", "Bass", 0.82f, 1, 1, 0.12f, -5.0f, 0.32f, 0.008f, 0.19f, 0.63f, 0.28f, 1800.0f, 0.22f, 0.08f, 0.19f, 0.12f, 0.12f, true, 0.25f),
        makePreset("Slow Bloom", "Pad", 0.56f, 3, 0, 0.42f, 9.0f, 0.0f, 1.25f, 2.2f, 0.78f, 4.8f, 3000.0f, 0.12f, 0.34f, 0.62f, 0.58f, 0.58f),
        makePreset("Pixel Rain", "Pluck", 0.68f, 2, 0, 0.30f, 7.0f, 0.0f, 0.004f, 0.12f, 0.18f, 0.24f, 7600.0f, 0.05f, 0.31f, 0.22f, 0.18f, 0.18f),
        makePreset("Zero Gravity", "Lead", 0.66f, 0, 2, 0.24f, -3.0f, 0.0f, 0.06f, 0.28f, 0.64f, 0.62f, 5200.0f, 0.14f, 0.24f, 0.28f, 0.35f, 0.35f),
        makePreset("Violet Gate", "Atmosphere", 0.60f, 3, 0, 0.35f, 12.0f, 0.0f, 0.55f, 1.8f, 0.70f, 3.2f, 3600.0f, 0.18f, 0.42f, 0.54f, 0.32f, 0.48f),
        makePreset("Chrome Dust", "Keys", 0.70f, 2, 0, 0.24f, -4.0f, 0.0f, 0.008f, 0.22f, 0.34f, 0.50f, 7200.0f, 0.07f, 0.25f, 0.20f, 0.20f, 0.28f),
        makePreset("Deep Orchid", "Bass", 0.84f, 1, 3, 0.20f, -7.0f, 0.48f, 0.006f, 0.24f, 0.66f, 0.32f, 1500.0f, 0.26f, 0.12f, 0.24f, 0.18f, 0.16f, true, 0.30f),
        makePreset("Neon Thread", "Lead", 0.64f, 1, 0, 0.30f, 8.0f, 0.0f, 0.025f, 0.18f, 0.55f, 0.46f, 5800.0f, 0.11f, 0.30f, 0.29f, 0.30f, 0.30f),
        makePreset("Paper Satellites", "Pad", 0.54f, 0, 3, 0.45f, 15.0f, 0.0f, 1.8f, 2.6f, 0.74f, 5.2f, 2600.0f, 0.10f, 0.46f, 0.70f, 0.50f, 0.62f),
        makePreset("Riser Bloom", "FX", 0.58f, 3, 1, 0.34f, 22.0f, 0.0f, 2.4f, 2.8f, 0.90f, 4.0f, 9000.0f, 0.04f, 0.58f, 0.80f, 0.64f, 0.70f),
        makePreset("Impact Cell", "FX", 0.88f, 2, 1, 0.46f, -12.0f, 0.58f, 0.001f, 0.08f, 0.05f, 0.38f, 2100.0f, 0.32f, 0.18f, 0.12f, 0.38f, 0.20f),
        makePreset("Glass Corridor", "Atmosphere", 0.58f, 0, 3, 0.30f, -10.0f, 0.0f, 0.90f, 1.9f, 0.77f, 4.4f, 4800.0f, 0.15f, 0.50f, 0.60f, 0.44f, 0.56f),
        makePreset("Soft Machine", "Keys", 0.68f, 0, 1, 0.20f, 3.0f, 0.0f, 0.03f, 0.42f, 0.58f, 0.90f, 4400.0f, 0.08f, 0.22f, 0.36f, 0.24f, 0.20f),
        makePreset("Static Halo", "Lead", 0.63f, 2, 0, 0.38f, 5.0f, 0.0f, 0.04f, 0.15f, 0.42f, 0.56f, 6800.0f, 0.21f, 0.34f, 0.33f, 0.28f, 0.36f),
        makePreset("Low Orbit", "Bass", 0.80f, 1, 1, 0.16f, 0.0f, 0.36f, 0.01f, 0.28f, 0.70f, 0.42f, 1250.0f, 0.18f, 0.10f, 0.18f, 0.20f, 0.12f, true, 0.20f),
        makePreset("Afterimage", "Pad", 0.52f, 3, 0, 0.50f, 18.0f, 0.0f, 2.1f, 2.2f, 0.80f, 5.8f, 2200.0f, 0.09f, 0.52f, 0.74f, 0.54f, 0.64f),

        // Новые 20 пресетов (444.1 hz Expansion)
        makePreset("444.1 Sub 808", "Bass", 0.92f, 0, 3, 0.15f, 0.0f, 0.75f, 0.002f, 0.68f, 0.35f, 0.32f, 880.0f, 0.15f, 0.0f, 0.2f, 0.0f, 0.0f, true, 0.42f, 0.06f),
        makePreset("Distorted Spinz", "Bass", 0.90f, 0, 1, 0.22f, 3.0f, 0.80f, 0.002f, 0.55f, 0.40f, 0.28f, 1350.0f, 0.24f, 0.0f, 0.2f, 0.0f, 0.04f, true, 0.65f, 0.04f),
        makePreset("Reese Tunnel", "Bass", 0.80f, 1, 1, 0.65f, 24.0f, 0.55f, 0.03f, 0.40f, 0.85f, 0.45f, 1100.0f, 0.28f, 0.12f, 0.30f, 0.20f, 0.18f, true, 0.35f, 0.12f),
        makePreset("Plugg Bell", "Pluck", 0.74f, 0, 3, 0.48f, 12.0f, 0.0f, 0.002f, 0.26f, 0.05f, 0.65f, 9200.0f, 0.12f, 0.36f, 0.28f, 0.34f, 0.42f),
        makePreset("Crystal Harp", "Pluck", 0.70f, 3, 2, 0.26f, -8.0f, 0.0f, 0.003f, 0.18f, 0.08f, 0.52f, 8400.0f, 0.09f, 0.32f, 0.24f, 0.30f, 0.38f),
        makePreset("Cyber Koto", "Pluck", 0.75f, 1, 2, 0.35f, 6.0f, 0.12f, 0.002f, 0.15f, 0.02f, 0.30f, 6400.0f, 0.34f, 0.25f, 0.18f, 0.22f, 0.24f, false, 0.22f),
        makePreset("Velvet Rhodes", "Keys", 0.72f, 0, 3, 0.32f, 5.0f, 0.18f, 0.015f, 0.55f, 0.48f, 0.85f, 3200.0f, 0.08f, 0.20f, 0.34f, 0.24f, 0.30f, false, 0.12f, 0.0f, 3.2f, 0.10f),
        makePreset("Lo-Fi Tape Keys", "Keys", 0.70f, 3, 0, 0.28f, 14.0f, 0.10f, 0.02f, 0.42f, 0.52f, 0.70f, 2700.0f, 0.14f, 0.16f, 0.38f, 0.20f, 0.36f, false, 0.18f, 0.0f, 1.4f, 0.14f),
        makePreset("Phantom Choir", "Pad", 0.58f, 0, 1, 0.44f, 19.0f, 0.15f, 0.85f, 1.6f, 0.82f, 3.6f, 3100.0f, 0.16f, 0.38f, 0.55f, 0.45f, 0.65f, false, 0.08f, 0.0f, 0.6f, 0.18f),
        makePreset("Astral Mist", "Pad", 0.55f, 3, 3, 0.52f, -16.0f, 0.0f, 1.40f, 2.4f, 0.85f, 4.9f, 2400.0f, 0.11f, 0.44f, 0.66f, 0.52f, 0.72f, false, 0.04f, 0.0f, 0.35f, 0.22f),
        makePreset("Purple Haze Pad", "Pad", 0.60f, 1, 2, 0.38f, 13.0f, 0.20f, 0.60f, 1.5f, 0.76f, 3.2f, 2900.0f, 0.19f, 0.35f, 0.48f, 0.40f, 0.55f, false, 0.15f),
        makePreset("Hyper Glide Lead", "Lead", 0.74f, 1, 2, 0.55f, 15.0f, 0.25f, 0.015f, 0.25f, 0.80f, 0.35f, 11500.0f, 0.18f, 0.28f, 0.32f, 0.30f, 0.32f, true, 0.28f, 0.09f),
        makePreset("Silk Whistle", "Lead", 0.70f, 0, 0, 0.25f, 4.0f, 0.0f, 0.04f, 0.20f, 0.88f, 0.45f, 5400.0f, 0.12f, 0.34f, 0.36f, 0.38f, 0.44f, true, 0.06f, 0.07f, 4.8f, 0.08f),
        makePreset("Acid Saw", "Lead", 0.76f, 1, 1, 0.40f, -6.0f, 0.30f, 0.005f, 0.22f, 0.35f, 0.25f, 3800.0f, 0.58f, 0.24f, 0.22f, 0.32f, 0.22f, true, 0.45f, 0.05f),
        makePreset("Nebula Drift", "Atmosphere", 0.56f, 0, 2, 0.34f, 21.0f, 0.0f, 1.10f, 2.1f, 0.72f, 4.5f, 3900.0f, 0.22f, 0.54f, 0.64f, 0.55f, 0.68f, false, 0.05f, 0.0f, 0.8f, 0.25f),
        makePreset("Midnight Rain", "Atmosphere", 0.60f, 3, 1, 0.26f, -14.0f, 0.12f, 0.35f, 1.2f, 0.64f, 2.8f, 4600.0f, 0.15f, 0.48f, 0.42f, 0.48f, 0.60f),
        makePreset("Laser Zap", "FX", 0.82f, 1, 2, 0.50f, 30.0f, 0.40f, 0.001f, 0.14f, 0.0f, 0.22f, 8200.0f, 0.45f, 0.35f, 0.16f, 0.45f, 0.35f, true, 0.38f, 0.18f),
        makePreset("Sub Drop", "FX", 0.90f, 0, 3, 0.20f, 0.0f, 0.85f, 0.005f, 1.45f, 0.0f, 0.90f, 620.0f, 0.20f, 0.10f, 0.35f, 0.15f, 0.28f, true, 0.30f, 0.25f),
        makePreset("Digital Arp", "Pluck", 0.72f, 2, 1, 0.36f, 9.0f, 0.15f, 0.002f, 0.14f, 0.10f, 0.20f, 7800.0f, 0.16f, 0.40f, 0.25f, 0.42f, 0.26f),
        makePreset("Dream Wave", "Pad", 0.58f, 0, 3, 0.48f, 12.0f, 0.18f, 0.75f, 1.8f, 0.80f, 4.2f, 3500.0f, 0.12f, 0.36f, 0.52f, 0.44f, 0.58f, false, 0.08f, 0.0f, 1.1f, 0.16f)
    };
    return presets;
}

} // namespace hz444
