#include "PluginProcessor.h"
#include "TestSupport.h"
#include <memory>
int main(){juce::ScopedJuceInitialiser_GUI init;
    { // Editable text uses the same units as the display and accepts decimal commas.
        auto textOwner = std::make_unique<LocationsProcessor>();
        auto& textProcessor = *textOwner;
        auto parse = [&] (const char* id, const char* text) { auto* p = textProcessor.apvts.getParameter (id); CHECK (p != nullptr); return p->convertFrom0to1 (p->getValueForText (text)); };
        CHECK (std::abs (parse ("blend", "50 %") - (0.5f)) < 0.02f);
        CHECK (std::abs (parse ("distance", "weit") - (1.0f)) < 0.02f);
        CHECK (std::abs (parse ("distance", "nah") - (0.0f)) < 0.02f);
        CHECK (std::abs (parse ("door", "offen") - (1.0f)) < 0.02f);
        CHECK (std::abs (parse ("door", "zu") - (0.0f)) < 0.02f);
        CHECK (std::abs (parse ("pan", "L 50 %") - (-0.5f)) < 0.02f);
        CHECK (std::abs (parse ("pan", "R 25 %") - (0.25f)) < 0.02f);
        CHECK (std::abs (parse ("echoTime", "x1,50") - (1.5f)) < 0.02f);
        CHECK (std::abs (parse ("room", "-3,5 dB") - (-3.5f)) < 0.02f);
    }

 auto p=std::make_unique<LocationsProcessor>();auto layout=p->getBusesLayout();layout.inputBuses.set(0,juce::AudioChannelSet::mono());layout.outputBuses.set(0,juce::AudioChannelSet::mono());CHECK(p->setBusesLayout(layout));p->prepareToPlay(48000,64);
 juce::AudioBuffer<float> b(1,32769);for(int i=0;i<b.getNumSamples();++i)b.setSample(0,i,float(.1*sin(i*.03)));
 loc::Engine ref;ref.prepare(48000);loc::Params params;params.distance=1;std::vector<float> l(b.getReadPointer(0),b.getReadPointer(0)+b.getNumSamples()),r=l;ref.process(l.data(),r.data(),(int)l.size(),params);
 juce::MidiBuffer midi;{NoAllocations guard;p->processBlock(b,midi);}for(int i=0;i<b.getNumSamples();++i)CHECK(b.getSample(0,i)==.5f*(l[(size_t)i]+r[(size_t)i]));
 auto* echo=p->apvts.getParameter("echoTime");echo->setValueNotifyingHost(echo->convertTo0to1(3));juce::MemoryBlock state;p->getStateInformation(state);echo->setValueNotifyingHost(echo->convertTo0to1(1));p->setStateInformation(state.getData(),(int)state.getSize());CHECK(std::abs(p->apvts.getRawParameterValue("echoTime")->load()-3)<1e-5f);
 for(int n:{0,1,7,31,8193}){b.setSize(1,n);b.clear();{NoAllocations guard;p->processBlock(b,midi);}}
 auto* place=p->apvts.getParameter("placeA");place->setValueNotifyingHost(place->convertTo0to1(16));echo->setValueNotifyingHost(echo->convertTo0to1(4));CHECK(p->getTailLengthSeconds()>20);
 puts("Locations processor: oversized mono block matches reference, bounded callbacks, state roundtrip passed");}
