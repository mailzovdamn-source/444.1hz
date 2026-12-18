#include "Presets.h"

namespace hz444 {

const std::vector<FactoryPreset>& factoryPresets() {
    static const std::vector<FactoryPreset> presets{
        {
            "Glass Memory", "Atmosphere",
            SynthParameters{0.62f, 0, 3, 0.28f, 11.0f, 0.0f, 0.42f, 1.4f, 0.68f, 3.8f,
                            4200.0f, 0.16f, 0.27f, 0.46f, 0.42f, 0.42f}
        },
        {
            "Soft Signal", "Keys",
            SynthParameters{0.72f, 0, 1, 0.18f, 4.0f, 0.0f, 0.012f, 0.34f, 0.52f, 0.75f,
                            6200.0f, 0.08f, 0.18f, 0.26f, 0.22f, 0.22f}
        },
        {
            "Night Current", "Bass",
            SynthParameters{0.82f, 1, 1, 0.12f, -5.0f, 0.32f, 0.008f, 0.19f, 0.63f, 0.28f,
                            1800.0f, 0.22f, 0.08f, 0.19f, 0.12f, 0.12f}
        },
        {
            "Slow Bloom", "Pad",
            SynthParameters{0.56f, 3, 0, 0.42f, 9.0f, 0.0f, 1.25f, 2.2f, 0.78f, 4.8f,
                            3000.0f, 0.12f, 0.34f, 0.62f, 0.58f, 0.58f}
        },
        {
            "Pixel Rain", "Pluck",
            SynthParameters{0.68f, 2, 0, 0.30f, 7.0f, 0.0f, 0.004f, 0.12f, 0.18f, 0.24f,
                            7600.0f, 0.05f, 0.31f, 0.22f, 0.18f, 0.18f}
        },
        {
            "Zero Gravity", "Lead",
            SynthParameters{0.66f, 0, 2, 0.24f, -3.0f, 0.0f, 0.06f, 0.28f, 0.64f, 0.62f,
                            5200.0f, 0.14f, 0.24f, 0.28f, 0.35f, 0.35f}
        },
        { "Violet Gate", "Atmosphere", SynthParameters{0.60f, 3, 0, 0.35f, 12.0f, 0.0f, 0.55f, 1.8f, 0.70f, 3.2f, 3600.0f, 0.18f, 0.42f, 0.54f, 0.32f, 0.48f} },
        { "Chrome Dust", "Keys", SynthParameters{0.70f, 2, 0, 0.24f, -4.0f, 0.0f, 0.008f, 0.22f, 0.34f, 0.50f, 7200.0f, 0.07f, 0.25f, 0.20f, 0.20f, 0.28f} },
        { "Deep Orchid", "Bass", SynthParameters{0.84f, 1, 3, 0.20f, -7.0f, 0.48f, 0.006f, 0.24f, 0.66f, 0.32f, 1500.0f, 0.26f, 0.12f, 0.24f, 0.18f, 0.16f} },
        { "Neon Thread", "Lead", SynthParameters{0.64f, 1, 0, 0.30f, 8.0f, 0.0f, 0.025f, 0.18f, 0.55f, 0.46f, 5800.0f, 0.11f, 0.30f, 0.29f, 0.30f, 0.30f} },
        { "Paper Satellites", "Pad", SynthParameters{0.54f, 0, 3, 0.45f, 15.0f, 0.0f, 1.8f, 2.6f, 0.74f, 5.2f, 2600.0f, 0.10f, 0.46f, 0.70f, 0.50f, 0.62f} },
        { "Riser Bloom", "FX", SynthParameters{0.58f, 3, 1, 0.34f, 22.0f, 0.0f, 2.4f, 2.8f, 0.90f, 4.0f, 9000.0f, 0.04f, 0.58f, 0.80f, 0.64f, 0.70f} },
        { "Impact Cell", "FX", SynthParameters{0.88f, 2, 1, 0.46f, -12.0f, 0.58f, 0.001f, 0.08f, 0.05f, 0.38f, 2100.0f, 0.32f, 0.18f, 0.12f, 0.38f, 0.20f} },
        { "Glass Corridor", "Atmosphere", SynthParameters{0.58f, 0, 3, 0.30f, -10.0f, 0.0f, 0.90f, 1.9f, 0.77f, 4.4f, 4800.0f, 0.15f, 0.50f, 0.60f, 0.44f, 0.56f} },
        { "Soft Machine", "Keys", SynthParameters{0.68f, 0, 1, 0.20f, 3.0f, 0.0f, 0.03f, 0.42f, 0.58f, 0.90f, 4400.0f, 0.08f, 0.22f, 0.36f, 0.24f, 0.20f} },
        { "Static Halo", "Lead", SynthParameters{0.63f, 2, 0, 0.38f, 5.0f, 0.0f, 0.04f, 0.15f, 0.42f, 0.56f, 6800.0f, 0.21f, 0.34f, 0.33f, 0.28f, 0.36f} },
        { "Low Orbit", "Bass", SynthParameters{0.80f, 1, 1, 0.16f, 0.0f, 0.36f, 0.01f, 0.28f, 0.70f, 0.42f, 1250.0f, 0.18f, 0.10f, 0.18f, 0.20f, 0.12f} },
        { "Afterimage", "Pad", SynthParameters{0.52f, 3, 0, 0.50f, 18.0f, 0.0f, 2.1f, 2.2f, 0.80f, 5.8f, 2200.0f, 0.09f, 0.52f, 0.74f, 0.54f, 0.64f} }
    };
    return presets;
}

} // namespace hz444

