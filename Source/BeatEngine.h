#pragma once

#include <JuceHeader.h>

// BeatFreak Phase 1: Core metric modulation engine
class BeatEngine {
public:
    struct MetricContext {
        int numerator = 4;
        int denominator = 4;
        double bpm = 120.0;
        double swing = 0.0;  // 0 = straight, 0.5 = triplet feel
        
        double secondsPerBeat() const {
            return 60.0 / bpm;
        }
        
        double secondsPerSubdivision(int subsPerBeat = 4) const {
            double swingFactor = 1.0 + swing * 0.5;  // Simple swing approximation
            return secondsPerBeat() / subsPerBeat * swingFactor;
        }
    };
    
    MetricContext base, modulated;
    double ratio = 1.0;
    
    void setModulationRatio(double r) {
        ratio = r;
        modulated.bpm = base.bpm * ratio;
    }
    
    // Find next coincidence in seconds from now (placeholder - no gcd on doubles)
    double nextCoincidence() const {
        return 0.0;
    }
    
    juce::String describeFeel() const {
        if (ratio > 1.01) return "Faster";
        if (ratio < 0.99) return "Slower";
        return "Same";
    }
};