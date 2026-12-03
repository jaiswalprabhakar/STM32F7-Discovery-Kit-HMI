#ifndef MODEL_HPP
#define MODEL_HPP

#include <gui/common/BikeTelemetry.hpp>
#include <stdint.h>

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();

    // Controls triggered from touchscreen (or physical handlebar buttons)
    void toggleLeftIndicator();
    void toggleRightIndicator();
    void cyclePasLevel();
    void toggleHeadlights();
    void toggleDemoMode();

    const BikeTelemetry& getTelemetry() const { return telemetry; }

protected:
    ModelListener* modelListener;
    BikeTelemetry  telemetry;

    uint32_t tickCount;
    float    phaseRad;
    float    batFloat;
    float    tripFloat;
    uint8_t  headlightState; // 0=OFF, 1=Low, 2=High, 3=Both

    void loadReferenceSnapshot();
    void stepDemoSimulation();
    void pollHardwareInputs();
};

#endif // MODEL_HPP
