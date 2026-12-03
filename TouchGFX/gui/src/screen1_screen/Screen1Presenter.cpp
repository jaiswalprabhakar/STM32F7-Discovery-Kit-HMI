#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{
}

void Screen1Presenter::activate()
{
    view.applyTelemetry(model->getTelemetry());
}

void Screen1Presenter::deactivate()
{
}

void Screen1Presenter::onTelemetryChanged(const BikeTelemetry& data)
{
    view.applyTelemetry(data);
}

void Screen1Presenter::onLeftTurnPressed()
{
    model->toggleLeftIndicator();
}

void Screen1Presenter::onRightTurnPressed()
{
    model->toggleRightIndicator();
}

void Screen1Presenter::onPasPressed()
{
    model->cyclePasLevel();
}

void Screen1Presenter::onHeadlightPressed()
{
    model->toggleHeadlights();
}

void Screen1Presenter::onDemoTogglePressed()
{
    model->toggleDemoMode();
}
