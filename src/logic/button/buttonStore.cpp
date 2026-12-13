#include "buttonStore.h"

std::vector<ButtonEnabled> ButtonStore::getButtonList() const
{
    std::vector<ButtonEnabled> res;
    for(auto& btn : buttonList){
        for(auto& phase : kButtonPhaseTable[(size_t)phase_]){
            if(phase.handle == btn.handle){//美术表连enabled一起压入给渲染？还是渲染查表？
                res.push_back(ButtonEnabled{btn, phase.enabled});
                break;
            }
        }
    }
    return res;
}

const Button *ButtonStore::getButton(ButtonHandle handle) const
{
    for(auto& btn : buttonList){
        if(btn.handle == handle) return &btn;
    }
    return nullptr;
}

void ButtonStore::setPhase(ButtonPhase phase)
{
    phase_ = phase;
    enabledMap_.fill(false);
    for(auto& btn : buttonList){
        for(auto& phase : kButtonPhaseTable[(size_t)phase]){
            if(phase.handle == btn.handle) enabledMap_[static_cast<size_t>(phase.handle)] = phase.enabled;
        }
    }
}

bool ButtonStore::isEnabled(ButtonHandle handle) const
{
    const size_t i = static_cast<size_t>(handle);
    return i < enabledMap_.size() && enabledMap_[i];
}

void ButtonStore::initButtonStore()
{
    buttonList.clear();
    buttonList.reserve(table_.size());
    for (const auto& btn : table_){
        buttonList.emplace_back(btn);
    }
}
