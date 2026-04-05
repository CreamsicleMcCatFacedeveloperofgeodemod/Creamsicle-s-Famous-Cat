#include GeodeGeode.hpp
#include GeodemodifyPlayLayer.hpp
#include GeodemodifyCCKeyboardDispatcher.hpp

using namespace geodeprelude;

struct InputFrame {
    int frame;
    bool down;
    int button;
    bool player1;
};

 Example 240 FPS macro
stdvectorInputFrame macro = {
    {0, true, 0, true},
    {12, false, 0, true},
    {48, true, 0, false},
    {60, false, 0, false},
    {120, true, 0, true},
    {140, false, 0, true}
};

bool showcaseMode = false;

class $modify(MyPlayLayer, PlayLayer) {
    int m_frame = 0;
    int m_macroIndex = 0;

    bool init(GJGameLevel level) {
        if (!PlayLayerinit(level)) return false;

        m_frame = 0;
        m_macroIndex = 0;

        loginfo(Creamsicle's Famous Cat Macro Loaded - Press S to toggle);
        return true;
    }

    void resetLevel() {
        PlayLayerresetLevel();
        m_frame = 0;
        m_macroIndex = 0;
    }

    void update(float dt) {
        PlayLayerupdate(dt);

        if (!showcaseMode) return;

        m_frame++;

        while (m_macroIndex  macro.size() &&
               m_frame = macro[m_macroIndex].frame) {
            auto& input = macro[m_macroIndex];
            PlayLayerhandleButton(input.down, input.button, input.player1);
            m_macroIndex++;
        }
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        if (showcaseMode) return;
        PlayLayerhandleButton(down, button, isPlayer1);
    }
};

class $modify(MyKeyboard, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat) {
        if (key == KEY_S && down && !repeat) {
            showcaseMode = !showcaseMode;
            loginfo(Showcase Mode {}, showcaseMode  ON  OFF);
        }
        return CCKeyboardDispatcherdispatchKeyboardMSG(key, down, repeat);
    }
};