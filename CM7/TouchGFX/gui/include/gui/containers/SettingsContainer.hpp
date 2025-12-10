#ifndef SETTINGSCONTAINER_HPP
#define SETTINGSCONTAINER_HPP

#include <gui_generated/containers/SettingsContainerBase.hpp>

class SettingsContainer : public SettingsContainerBase
{
public:
    SettingsContainer();
    virtual ~SettingsContainer() {}

    virtual void initialize();
protected:
};

#endif // SETTINGSCONTAINER_HPP
