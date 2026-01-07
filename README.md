# Waveshaper

This is a VST3/AU waveshaper plugin made with [JUCE](https://juce.com/). The sole purpose of this plugin is to showcase and test the performance of my `Waveshaper` class in [punk_dsp](https://github.com/gmoican/punk_dsp).

[![Waveshaper](https://github.com/gmoican/Waveshaper/actions/workflows/build.yml/badge.svg)](https://github.com/gmoican/Waveshaper/actions/workflows/build.yml)

![DemoImage](docs/demo.png)

## Introduction

The `Waveshaper` class implements four different waveshaping algorithms commonly used in audio processing for distortion, saturation, and harmonic enhancement. Each algorithm offers distinct sonic characteristics, from smooth soft clipping to aggressive hard clipping, although the sound depends mainly on how you combine these functions with other processors. Check out the following picture to see the visual representation of each waveshaper function:

Unity in/out gain    |  Output gain increased    | Input gain increased
:-------------------------:|:-------------------------:|:-------------------------:
![](docs/waveshaper_1.png) |![](docs/waveshaper_2.png) |![](docs/waveshaper_3.png)

## Features

- **Four waveshaping algorithms**: Soft Clipper, Hard Clipper, Tanh Clipper, and ArcTan Clipper. See the picture above to see a comparison of the different curves.
- **Flexible processing**: Process individual samples or entire audio buffers.
- **Configurable parameters**:
    - `drive`: Input gain, modifies the waveshaper behaviour.
    - `outGain`: Output gain, intended to be used for compensating the volume difference.
    - `biasPre`: Bias introduced before applying `drive`, modifies the DC offset for asymmetric shaping.
    - `biasPost`: Bias introduced after applying `drive`, modifies the DC offset for asymmetric shaping.

## Usage examples

```cpp
// --- PluginProcessor.h ---
#include "punk_dsp/punk_dsp.h"

class PluginProcessor : public juce::AudioProcessor
{
public:
    /* Your processor public stuff
     * ...
     */
private:
    /* Your processor private stuff
     * ...
     */
    punk_dsp::Waveshaper waveshaper;
};

// --- PluginProcessor.cpp ---
void PluginProcessor::updateParameters()
{
    // Your code...

    waveshaper.setDrive( newDrive );      	// Make sure this values are in linear range
    waveshaper.setOutGain( newOutGain );    // Make sure this values are in linear range
    waveshaper.setBiasPre( newBias );  		// Between -1.0 and 1.0
    waveshaper.setBiasPost( newBias );    	// Between -1.0 and 1.0

    // Your code...
}

void PunkOTTProcessor::processBlock (juce::AudioBuffer<float>& buffer)
{
    // Sample application
    for (int channel = 0; channel < numChannels; ++channel)
    {
        float* channelData = inputBuffer.getWritePointer(channel);
        for (int sample = 0; sample < numSamples; ++sample)
            channelData[sample] = applySoftClipper(channelData[sample]);
            channelData[sample] = applyHardClipper(channelData[sample]);
            channelData[sample] = applyTanhClipper(channelData[sample]);
            channelData[sample] = applyATanClipper(channelData[sample]);
    }

    // Buffer application
    waveshaper.applySoftClipper(buffer);
    waveshaper.applyHardClipper(buffer);
    waveshaper.applyTanhClipper(buffer);
    waveshaper.applyATanClipper(buffer);
}
```

## Plugins that make use of this waveshaper
* [PunkOTT](https://github.com/gmoican/PunkOTT) and [PunkOTT-MB](https://github.com/gmoican/PunkOTT-MB), my take on OTT-style processors.

